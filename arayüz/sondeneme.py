# main.py
from ui import Ui_MainWindow
import sys
import os
import struct
import time  # HYİ'ye gönderimde ≥100ms aralık için
from PyQt5 import QtWidgets, QtGui, QtCore
import serial
from serial.tools import list_ports
import threading

BAUDRATES = ["9600", "19200", "38400", "57600", "115200"]


class HyiPacketParser:
    """
    HYİ 78 baytlık paket parser'ı:
      Header: 0xFF 0xFF 0x54 0x52  (Bytes 1..4)
      Byte 5: Takım ID (uint8)
      Byte 6: Sayaç (uint8)
      Byte 7..74: Float32 alanlar (ve Byte 75'te Durum uint8)
      Byte 76: Checksum (sum(Byte5..Byte75) % 256)
      Byte 77..78: 0x0D 0x0A (footer)
    """
    HEADER = b'\xFF\xFF\x54\x52'
    TAIL = b'\x0D\x0A'
    LEN = 78
    ENDIAN = '<'  # Little-endian float32; gerekirse '>' yap

    @staticmethod
    def _f(pkt: bytes, start: int) -> float:
        return struct.unpack(HyiPacketParser.ENDIAN + 'f', pkt[start:start+4])[0]

    @staticmethod
    def extract(buf: bytearray):
        """
        Tampondan geçerli bir 78 baytlık paket çıkarır.
        Geçerliyse paketi döndürür ve tampondan siler; yoksa None döner.
        """
        while True:
            i = buf.find(HyiPacketParser.HEADER)
            if i < 0:
                # Header yoksa, tamponu çok küçültmeyelim; son 3 baytı sakla
                if len(buf) > 3:
                    del buf[:-3]
                return None

            if len(buf) - i < HyiPacketParser.LEN:
                # Paket henüz tamamen gelmemiş
                return None

            pkt = bytes(buf[i:i+HyiPacketParser.LEN])

            # Footer kontrolü (Bytes 77..78 -> index 76..77)
            if pkt[76] != 0x0D or pkt[77] != 0x0A:
                # Yanlış hizalanmış olabilir; header'dan 1 bayt sonrası ile tekrar dene
                del buf[:i+1]
                continue

            # Checksum: Byte 5..75 (0-based: index 4..74)
            chk = sum(pkt[4:75]) & 0xFF
            if pkt[75] != chk:
                # Bozuk paket; 1 bayt kaydır
                del buf[:i+1]
                continue

            # Geçerli paket; tampondan çıkar ve döndür
            del buf[:i+HyiPacketParser.LEN]
            return pkt

    @staticmethod
    def parse(pkt: bytes):
        """
        78 baytlık geçerli paketi alan sözlüğe çevirir.
        1-based -> 0-based indekslere göre alanlar:
          5: team_id, 6: counter,
          7..10: irtifa (float32),
          11..14: roket gps irtifa (gps_alt),
          15..18: lat, 19..22: lon,
          23..26: gy_alt, 27..30: gy_lat, 31..34: gy_lon,
          35..38: stage_alt, 39..42: stage_lat, 43..46: stage_lon,
          47..50: gyro X(roll), 51..54: gyro Y(pitch), 55..58: gyro Z(yaw),
          59..62: ax, 63..66: ay, 67..70: az,
          71..74: angle,
          75: status (uint8)
        """
        try:
            team_id = pkt[4]
            counter = pkt[5]

            data = {
                'team_id': team_id,
                'counter': counter,

                # 7..10
                'irtifa':   HyiPacketParser._f(pkt, 6),

                # 11..14
                'gps_alt':  HyiPacketParser._f(pkt, 10),

                # 15..18, 19..22
                'lat':      HyiPacketParser._f(pkt, 14),
                'lon':      HyiPacketParser._f(pkt, 18),

                # Görev yükü GPS
                'gy_alt':   HyiPacketParser._f(pkt, 22),  # 23..26
                'gy_lat':   HyiPacketParser._f(pkt, 26),  # 27..30
                'gy_lon':   HyiPacketParser._f(pkt, 30),  # 31..34

                # Kademe
                'stage_alt': HyiPacketParser._f(pkt, 34),  # 35..38
                'stage_lat': HyiPacketParser._f(pkt, 38),  # 39..42
                'stage_lon': HyiPacketParser._f(pkt, 42),  # 43..46

                # Gyro (X=roll, Y=pitch, Z=yaw varsayıldı) -> dps
                'roll':     HyiPacketParser._f(pkt, 46),  # 47..50
                'pitch':    HyiPacketParser._f(pkt, 50),  # 51..54
                'yaw':      HyiPacketParser._f(pkt, 54),  # 55..58

                # İvme -> g
                'ax':       HyiPacketParser._f(pkt, 58),  # 59..62
                'ay':       HyiPacketParser._f(pkt, 62),  # 63..66
                'az':       HyiPacketParser._f(pkt, 66),  # 67..70

                # Açı
                'angle':    HyiPacketParser._f(pkt, 70),  # 71..74

                # Durum
                'status':   pkt[74],  # Byte 75
            }

            # UI'nin kullandığı 'alt' anahtarını gps_alt ile eşitle
            data['alt'] = data['gps_alt']
            return data

        except Exception as e:
            raise ValueError(f"Paket çözümlenemedi: {e}")

    @staticmethod
    def log_line(d: dict) -> str:
        return (
            f"[PKT] team={d['team_id']} cnt={d['counter']} "
            f"lat={d['lat']:.6f} lon={d['lon']:.6f} "
            f"gps_alt={d['gps_alt']:.1f} gy_alt={d['gy_alt']:.1f} "
            f"yaw/pitch/roll={d['yaw']:.1f}/{d['pitch']:.1f}/{d['roll']:.1f} "
            f"ax/ay/az={d['ax']:.2f}/{d['ay']:.2f}/{d['az']:.2f} "
            f"status={d['status']}"
        )


class SerialReader(QtCore.QThread):
    line_received = QtCore.pyqtSignal(str)       # Log satırı (metin)
    bytes_received = QtCore.pyqtSignal(bytes)    # Geçerli 78B paket (forward için)
    packet_received = QtCore.pyqtSignal(object)  # Çözümlenmiş sözlük (UI güncelleme)

    def __init__(self, port_name: str, baudrate: int, parent=None):
        super().__init__(parent)
        self.port_name = port_name
        self.baudrate = baudrate
        self._ser = None
        self._running = True
        self._lock = threading.Lock()

    def run(self):
        try:
            # 8-N-1'i açıkça belirt (HYİ isterleri)
            self._ser = serial.Serial(
                self.port_name,
                self.baudrate,
                bytesize=serial.EIGHTBITS,
                parity=serial.PARITY_NONE,
                stopbits=serial.STOPBITS_ONE,
                timeout=0.1  # iş parçacığı hızlı dönebilsin
            )
        except Exception as e:
            self.line_received.emit(f"[ERR] Port açılamadı: {e}")
            return

        buf = bytearray()
        while self._running:
            try:
                chunk = self._ser.read(256)
                if chunk:
                    buf.extend(chunk)
                    # Tampondan bir veya birden fazla paket çıkar
                    while True:
                        pkt = HyiPacketParser.extract(buf)
                        if pkt is None:
                            break
                        # Geçerli paket: ham ve parse edilmiş halde yayımla
                        self.bytes_received.emit(pkt)
                        try:
                            data = HyiPacketParser.parse(pkt)
                            self.packet_received.emit(data)
                            self.line_received.emit(HyiPacketParser.log_line(data))
                        except Exception as ex:
                            self.line_received.emit(f"[ERR] Parse: {ex}")
            except Exception as e:
                self.line_received.emit(f"[ERR] Okuma hatası: {e}")
                break

        try:
            if self._ser and self._ser.is_open:
                self._ser.close()
        except Exception:
            pass

    def write(self, data: bytes):
        try:
            with self._lock:
                if self._ser and self._ser.is_open:
                    self._ser.write(data)
        except Exception:
            pass

    def stop(self):
        self._running = False


class MainWindow(QtWidgets.QMainWindow):
    def __init__(self):
        super().__init__()
        self.ui = Ui_MainWindow()
        self.ui.setupUi(self)

        # --- Üst toolbar ile SUNGUR / TEKNOFEST sayfaları arasında geçiş ---
        act_sungur = QtWidgets.QAction("SUNGUR", self)
        act_teknofest = QtWidgets.QAction("TEKNOFEST", self)
        act_sungur.setCheckable(True)
        act_teknofest.setCheckable(True)
        group = QtWidgets.QActionGroup(self)
        group.setExclusive(True)
        group.addAction(act_sungur)
        group.addAction(act_teknofest)
        act_sungur.setChecked(True)
        self.ui.toolBar_2.clear()
        self.ui.toolBar_2.addAction(act_sungur)
        self.ui.toolBar_2.addAction(act_teknofest)
        act_sungur.triggered.connect(lambda: self.ui.hakem_tab.setCurrentIndex(0))
        act_teknofest.triggered.connect(lambda: self.ui.hakem_tab.setCurrentIndex(1))

        # --- Logolar (yol sabitleme) ---
        BASE_DIR = getattr(sys, "_MEIPASS", os.path.dirname(os.path.abspath(__file__)))
        logo1 = os.path.join(BASE_DIR, "sungurarayüz", "sungurrari.png")
        logo2 = os.path.join(BASE_DIR, "sungurarayüz", "Teknofest_logo.png")

        if os.path.exists(logo1):
            self.ui.sungur_logo.setPixmap(QtGui.QPixmap(logo1))
        if os.path.exists(logo2):
            self.ui.teknofest_logo.setPixmap(QtGui.QPixmap(logo2))

        # --- İç durum ---
        self.ground_thread = None
        self.hakem_thread = None
        self.ground_connected = False
        self.hakem_connected = False

        # HYİ hız limiti için zaman damgası
        self._last_hakem_tx = 0.0

        # --- Grafik yerine düz metin panelleri + GY irtifa yazısı ---
        self._setup_text_panels()

        # --- MİLAT EŞİKLERİ ve DURUMLAR ---
        self.milestone_thresholds = [10.0, 300.0, 600.0]
        self.milestone_done = [False, False, False]

        # --- Baud listelerini doldur ---
        self.ui.baudrate_list_ground.addItems(BAUDRATES)
        self.ui.baudrate_list_hakem.addItems(BAUDRATES)

        # Ground (SUNGUR) tarafında kullanıcı seçebilir; 115200'e konumlandır
        idx_g = self.ui.baudrate_list_ground.findText("115200")
        if idx_g >= 0:
            self.ui.baudrate_list_ground.setCurrentIndex(idx_g)

        # Hakem (TEKNOFEST) tarafı HYİ isterine göre 19200 sabit
        idx_h = self.ui.baudrate_list_hakem.findText("19200")
        if idx_h >= 0:
            self.ui.baudrate_list_hakem.setCurrentIndex(idx_h)
        self.ui.baudrate_list_hakem.setEnabled(False)  # sabit

        # --- Port listelerini doldur ve tazeleme kancaları ---
        self.refresh_ports()
        self.ui.port_list_ground.mousePressEvent = self._wrap_refresh(self.ui.port_list_ground.mousePressEvent)
        self.ui.port_list_hakem.mousePressEvent = self._wrap_refresh(self.ui.port_list_hakem.mousePressEvent)

        # --- Bağlan/Kopar butonları ---
        self.ui.ground_station_connect.clicked.connect(self.toggle_ground)
        self.ui.hakem_station_connect.clicked.connect(self.toggle_hakem)

        # --- Durum tablosunu başlat ---
        self._init_status_table()

        self.statusBar().showMessage("Hazır: Port seçip BAĞLAN'a basın.")

    # ===== Grafik yerine düz metin kurulumları + GY irtifa yazısı =====
    def _setup_text_panels(self):
        # 1) Görev yükü irtifa tabı (self.ui.tab) içinde yazı alanı oluştur
        if hasattr(self.ui, "graphicsView"):
            self.ui.graphicsView.hide()
        self.gy_irtifa_label_title = QtWidgets.QLabel("<b>Görev Yükü İrtifa:</b>")
        self.gy_irtifa_label_value = QtWidgets.QLabel("—")
        layout_gy = QtWidgets.QFormLayout()
        layout_gy.setContentsMargins(12, 12, 12, 12)
        layout_gy.addRow(self.gy_irtifa_label_title, self.gy_irtifa_label_value)
        if self.ui.tab.layout() is None:
            self.ui.tab.setLayout(layout_gy)
        else:
            old = self.ui.tab.layout()
            QtWidgets.QWidget().setLayout(old)
            self.ui.tab.setLayout(layout_gy)

        # 2) Jiroskop sayfası: GraphicsView yerine form + label (dps ve Açı/Durum göstergeleri)
        self.lbl_yaw = QtWidgets.QLabel("—")
        self.lbl_pitch = QtWidgets.QLabel("—")
        self.lbl_roll = QtWidgets.QLabel("—")
        self.lbl_angle = QtWidgets.QLabel("—")
        self.lbl_status = QtWidgets.QLabel("—")
        if hasattr(self.ui, "jiroskop_grafik"):
            self.ui.jiroskop_grafik.hide()
        layout_gyro = QtWidgets.QFormLayout()
        layout_gyro.setContentsMargins(8, 8, 8, 8)
        layout_gyro.addRow("Yaw (°/s):", self.lbl_yaw)
        layout_gyro.addRow("Pitch (°/s):", self.lbl_pitch)
        layout_gyro.addRow("Roll (°/s):", self.lbl_roll)
        layout_gyro.addRow("Açı (°):", self.lbl_angle)
        layout_gyro.addRow("Durum:", self.lbl_status)
        if self.ui.page_3.layout() is None:
            self.ui.page_3.setLayout(layout_gyro)
        else:
            old = self.ui.page_3.layout()
            QtWidgets.QWidget().setLayout(old)
            self.ui.page_3.setLayout(layout_gyro)

        # 3) İvme sayfası: GraphicsView yerine form + label (g)
        self.lbl_ax = QtWidgets.QLabel("—")
        self.lbl_ay = QtWidgets.QLabel("—")
        self.lbl_az = QtWidgets.QLabel("—")
        if hasattr(self.ui, "roket_ivme_grafik"):
            self.ui.roket_ivme_grafik.hide()
        layout_acc = QtWidgets.QFormLayout()
        layout_acc.setContentsMargins(8, 8, 8, 8)
        layout_acc.addRow("Ax (g):", self.lbl_ax)
        layout_acc.addRow("Ay (g):", self.lbl_ay)
        layout_acc.addRow("Az (g):", self.lbl_az)
        if self.ui.page_2.layout() is None:
            self.ui.page_2.setLayout(layout_acc)
        else:
            old = self.ui.page_2.layout()
            QtWidgets.QWidget().setLayout(old)
            self.ui.page_2.setLayout(layout_acc)

    # ===== Durum tablosu =====
    def _init_status_table(self):
        # Başlangıçta 3 satır "BEKLİYOR" + gri
        for row in range(3):
            item = QtWidgets.QTableWidgetItem("BEKLİYOR")
            item.setTextAlignment(QtCore.Qt.AlignCenter)
            item.setFlags(item.flags() & ~QtCore.Qt.ItemIsEditable)
            item.setForeground(QtGui.QBrush(QtGui.QColor("#616161")))
            self.ui.durum_tablosu.setItem(row, 0, item)
        # Progress bar 0
        self.ui.gorev_durumu.setValue(0)

    def _set_table_status(self, row: int, ok: bool):
        cur = self.ui.durum_tablosu.item(row, 0)
        if not cur:
            cur = QtWidgets.QTableWidgetItem()
            self.ui.durum_tablosu.setItem(row, 0, cur)
        cur.setText("BAŞARILI" if ok else "BEKLİYOR")
        cur.setTextAlignment(QtCore.Qt.AlignCenter)
        color = QtGui.QColor("#2e7d32") if ok else QtGui.QColor("#616161")
        cur.setForeground(QtGui.QBrush(color))

    def _update_progress_from_milestones(self):
        total = len(self.milestone_done)
        done = sum(1 for x in self.milestone_done if x)
        pct = int(100 * done / total) if total else 0
        self.ui.gorev_durumu.setValue(pct)

    # Combobox'a tıklanınca port listesini yenile
    def _wrap_refresh(self, orig_handler):
        def handler(event):
            self.refresh_ports()
            return orig_handler(event)
        return handler

    def refresh_ports(self):
        ports = [p.device for p in list_ports.comports()]
        for combo in (self.ui.port_list_ground, self.ui.port_list_hakem):
            current = combo.currentText()
            combo.clear()
            combo.addItems(ports)
            if current and current in ports:
                combo.setCurrentText(current)
        if not ports:
            self.statusBar().showMessage("Port bulunamadı (cihaz bağlı mı?).", 4000)

    # --- SUNGUR tarafı ---
    def toggle_ground(self):
        if not self.ground_connected:
            port = self.ui.port_list_ground.currentText().strip()
            if not port:
                self.statusBar().showMessage("SUNGUR için port seçin.", 4000)
                return
            baud = int(self.ui.baudrate_list_ground.currentText())
            self.ground_thread = SerialReader(port, baud)
            self.ground_thread.line_received.connect(lambda line: self.handle_line(line, source="SUNGUR"))
            self.ground_thread.bytes_received.connect(self.forward_to_hakem)   # Geçerli paketleri hakeme ilet
            self.ground_thread.packet_received.connect(self.handle_packet)     # UI güncelle
            self.ground_thread.start()
            self.ground_connected = True
            self.ui.ground_station_connect.setText("KOPAR")
            self.ui.port_list_ground.setEnabled(False)
            self.ui.baudrate_list_ground.setEnabled(False)
            self.statusBar().showMessage(f"SUNGUR bağlı: {port} @ {baud}")
        else:
            self._stop_thread("ground")
            self.statusBar().showMessage("SUNGUR bağlantısı kapatıldı.", 3000)

    # --- TEKNOFEST (hakem) tarafı ---
    def toggle_hakem(self):
        if not self.hakem_connected:
            port = self.ui.port_list_hakem.currentText().strip()
            if not port:
                self.statusBar().showMessage("TEKNOFEST için port seçin.", 4000)
                return
            baud = 19200  # HYİ sabit ister: 19200
            self.hakem_thread = SerialReader(port, baud)
            # İstersen hakemden gelenleri de loglamak için açık bırak
            self.hakem_thread.line_received.connect(lambda line: self.handle_line(line, source="TEKNOFEST"))
            # Hakemden paket gelirse UI'de görmek istersen aç:
            # self.hakem_thread.packet_received.connect(self.handle_packet)
            self.hakem_thread.start()
            self.hakem_connected = True
            self.ui.hakem_station_connect.setText("KOPAR")
            self.ui.port_list_hakem.setEnabled(False)
            self.ui.baudrate_list_hakem.setEnabled(False)  # sabit kaldığından kapalı
            self.statusBar().showMessage(f"TEKNOFEST bağlı: {port} @ {baud}")
        else:
            self._stop_thread("hakem")
            self.statusBar().showMessage("TEKNOFEST bağlantısı kapatıldı.", 3000)

    def _stop_thread(self, which):
        if which == "ground" and self.ground_thread:
            self.ground_thread.stop()
            self.ground_thread.wait(1500)
            self.ground_thread = None
            self.ground_connected = False
            self.ui.ground_station_connect.setText("BAĞLAN")
            self.ui.port_list_ground.setEnabled(True)
            self.ui.baudrate_list_ground.setEnabled(True)
        if which == "hakem" and self.hakem_thread:
            self.hakem_thread.stop()
            self.hakem_thread.wait(1500)
            self.hakem_thread = None
            self.hakem_connected = False
            self.ui.hakem_station_connect.setText("BAĞLAN")
            self.ui.port_list_hakem.setEnabled(True)
            # HYİ isterine göre baud hep sabit kalmalı; tekrar etkinleştirmiyoruz
            self.ui.baudrate_list_hakem.setEnabled(False)

    # === Log satırı (konsola yaz) ===
    def handle_line(self, line: str, source: str):
        raw = line.strip()
        print(f"{source}> {raw}", flush=True)

    # === Çözümlenmiş HYİ paketi geldikçe UI güncelle ===
    def handle_packet(self, kv: dict):
        self._update_text_labels(kv)

    # === UI yazıları + eşiğe göre durumlar ===
    def _update_text_labels(self, kv):
        def get_float(*names):
            for n in names:
                if n in kv and kv[n] is not None:
                    try:
                        if isinstance(kv[n], (int, float)):
                            return float(kv[n])
                        return float(str(kv[n]).replace(",", "."))  # locale toleransı
                    except:
                        pass
            return None

        # Roket GPS
        lat = get_float("lat", "latitude", "enlem", "gy_lat")  # var olan alan adlarıyla uyum
        lon = get_float("lon", "longitude", "boylam", "gy_lon")
        alt = get_float("alt", "altitude", "irtifa", "gps_alt", "gy_alt")

        if lat is not None and hasattr(self.ui, "enlem_info"):
            self.ui.enlem_info.setText(f"{lat:.6f}")
        if lon is not None and hasattr(self.ui, "boylam_info"):
            self.ui.boylam_info.setText(f"{lon:.6f}")
        if alt is not None and hasattr(self.ui, "GPS_irtifa_info"):
            self.ui.GPS_irtifa_info.setText(f"{alt:.2f} m")
            # Görev yükü irtifa etiketi (ilk tab)
            self.gy_irtifa_label_value.setText(f"{alt:.2f} m")
            # Milatları güncelle (eşikler)
            self._update_milestones(alt)

        # Görev yükü GPS (varsa)
        gy_lat = get_float("gy_lat", "gorev_yuku_lat", "payload_lat")
        gy_lon = get_float("gy_lon", "gorev_yuku_lon", "payload_lon")
        if gy_lat is None and lat is not None:
            gy_lat = lat
        if gy_lon is None and lon is not None:
            gy_lon = lon
        if gy_lat is not None and hasattr(self.ui, "Gorev_yuku_enlem_info"):
            self.ui.Gorev_yuku_enlem_info.setText(f"{gy_lat:.6f}")
        if gy_lon is not None and hasattr(self.ui, "label_6"):
            # Not: Projedeki label_6'nın GY boylam gösterdiğini varsayıyoruz.
            self.ui.label_6.setText(f"{gy_lon:.6f}")

        # Jiroskop (dps)
        yaw = get_float("yaw")
        pitch = get_float("pitch")
        roll = get_float("roll")
        if yaw is not None:
            self.lbl_yaw.setText(f"{yaw:.1f}")
        if pitch is not None:
            self.lbl_pitch.setText(f"{pitch:.1f}")
        if roll is not None:
            self.lbl_roll.setText(f"{roll:.1f}")

        # İvme (g)
        ax = get_float("ax")
        ay = get_float("ay")
        az = get_float("az")
        if ax is not None:
            self.lbl_ax.setText(f"{ax:.3f}")
        if ay is not None:
            self.lbl_ay.setText(f"{ay:.3f}")
        if az is not None:
            self.lbl_az.setText(f"{az:.3f}")

        # Açı (°) ve Durum
        angle = get_float("angle")
        if angle is not None:
            self.lbl_angle.setText(f"{angle:.1f}")
        status = kv.get("status", None)
        if status is not None:
            try:
                self.lbl_status.setText(str(int(status)))
            except Exception:
                self.lbl_status.setText("—")

    def _update_milestones(self, altitude: float):
        # Eşiği geçen her satır “BAŞARILI” olsun; progress bu sayıya göre güncellensin
        for i, thr in enumerate(self.milestone_thresholds):
            if not self.milestone_done[i] and altitude >= thr:
                self.milestone_done[i] = True
                self._set_table_status(i, True)
        self._update_progress_from_milestones()

    def forward_to_hakem(self, data: bytes):
        # Geçerli 78B paketleri hakem portuna gönder (≥100 ms aralık)
        if self.hakem_connected and self.hakem_thread:
            now = time.monotonic()
            if now - getattr(self, "_last_hakem_tx", 0.0) < 0.10:
                return  # HYİ ister: min 100 ms
            self._last_hakem_tx = now
            self.hakem_thread.write(data)

    def closeEvent(self, event):
        try:
            self._stop_thread("ground")
            self._stop_thread("hakem")
        except Exception:
            pass
        super().closeEvent(event)


def main():
    app = QtWidgets.QApplication(sys.argv)
    w = MainWindow()
    w.show()
    sys.exit(app.exec_())


if __name__ == "__main__":
    main()
