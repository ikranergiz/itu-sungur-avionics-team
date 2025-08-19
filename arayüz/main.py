# main.py
from ui import Ui_MainWindow
import sys
import os
from PyQt5 import QtWidgets, QtGui, QtCore
import serial
from serial.tools import list_ports
import threading

BAUDRATES = ["9600", "19200", "38400", "57600", "115200"]


class SerialReader(QtCore.QThread):
    line_received = QtCore.pyqtSignal(str)    # her okunan satır (string)
    bytes_received = QtCore.pyqtSignal(bytes) # ham bayt sinyali

    def __init__(self, port_name: str, baudrate: int, parent=None):
        super().__init__(parent)
        self.port_name = port_name
        self.baudrate = baudrate
        self._ser = None
        self._running = True
        self._lock = threading.Lock()

    def run(self):
        try:
            self._ser = serial.Serial(self.port_name, self.baudrate, timeout=1)
        except Exception as e:
            self.line_received.emit(f"[ERR] Port açılamadı: {e}")
            return

        while self._running:
            try:
                raw = self._ser.readline()
                if raw:
                    self.bytes_received.emit(raw)  # forward için
                    try:
                        line = raw.decode("utf-8", errors="ignore").strip()
                    except Exception:
                        line = str(raw)
                    self.line_received.emit(line)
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
        logo1 = os.path.join(BASE_DIR, "sungurarayüz", "sungur_logo_siyah.png")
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

        # --- Grafik yerine düz metin panelleri + GY irtifa yazısı ---
        self._setup_text_panels()

        # --- MİLAT EŞİKLERİ ve DURUMLAR ---
        # 3 satır için (Kalkış, Yeni Satır, İkinci Ayrılma) irtifa eşikleri (metre):
        self.milestone_thresholds = [10.0, 300.0, 600.0]  # istediğin gibi değiştir
        self.milestone_done = [False, False, False]       # her satır için tamamlandı mı?

        # --- Baud listelerini doldur ---
        self.ui.baudrate_list_ground.addItems(BAUDRATES)
        self.ui.baudrate_list_hakem.addItems(BAUDRATES)
        for combo in (self.ui.baudrate_list_ground, self.ui.baudrate_list_hakem):
            idx = combo.findText("115200")
            if idx >= 0:
                combo.setCurrentIndex(idx)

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
        # tab içine yerleştir
        if self.ui.tab.layout() is None:
            self.ui.tab.setLayout(layout_gy)
        else:
            # varsa değiştir
            old = self.ui.tab.layout()
            QtWidgets.QWidget().setLayout(old)
            self.ui.tab.setLayout(layout_gy)

        # 2) Jiroskop sayfası: GraphicsView yerine form + label
        self.lbl_yaw = QtWidgets.QLabel("—")
        self.lbl_pitch = QtWidgets.QLabel("—")
        self.lbl_roll = QtWidgets.QLabel("—")
        if hasattr(self.ui, "jiroskop_grafik"):
            self.ui.jiroskop_grafik.hide()
        layout_gyro = QtWidgets.QFormLayout()
        layout_gyro.setContentsMargins(8, 8, 8, 8)
        layout_gyro.addRow("Yaw (°):", self.lbl_yaw)
        layout_gyro.addRow("Pitch (°):", self.lbl_pitch)
        layout_gyro.addRow("Roll (°):", self.lbl_roll)
        if self.ui.page_3.layout() is None:
            self.ui.page_3.setLayout(layout_gyro)
        else:
            old = self.ui.page_3.layout()
            QtWidgets.QWidget().setLayout(old)
            self.ui.page_3.setLayout(layout_gyro)

        # 3) İvme sayfası: GraphicsView yerine form + label
        self.lbl_ax = QtWidgets.QLabel("—")
        self.lbl_ay = QtWidgets.QLabel("—")
        self.lbl_az = QtWidgets.QLabel("—")
        if hasattr(self.ui, "roket_ivme_grafik"):
            self.ui.roket_ivme_grafik.hide()
        layout_acc = QtWidgets.QFormLayout()
        layout_acc.setContentsMargins(8, 8, 8, 8)
        layout_acc.addRow("Ax (m/s²):", self.lbl_ax)
        layout_acc.addRow("Ay (m/s²):", self.lbl_ay)
        layout_acc.addRow("Az (m/s²):", self.lbl_az)
        if self.ui.page_2.layout() is None:
            self.ui.page_2.setLayout(layout_acc)
        else:
            old = self.ui.page_2.layout()
            QtWidgets.QWidget().setLayout(old)
            self.ui.page_2.setLayout(layout_acc)

    # ===== Durum tablosu =====
    def _init_status_table(self):
        # Başlangıçta 3 satırın hücrelerine "BEKLİYOR" yaz ve gri yap
        for row in range(3):
            item = QtWidgets.QTableWidgetItem("BEKLİYOR")
            item.setTextAlignment(QtCore.Qt.AlignCenter)
            item.setFlags(item.flags() & ~QtCore.Qt.ItemIsEditable)
            item.setForeground(QtGui.QBrush(QtGui.QColor("#616161")))  # gri
            self.ui.durum_tablosu.setItem(row, 0, item)
        # Progress bar'ı da 0 yap
        self.ui.gorev_durumu.setValue(0)

    def _set_table_status(self, row: int, ok: bool):
        # Hücrenin metnini ve rengini güncelle
        cur = self.ui.durum_tablosu.item(row, 0)
        if not cur:
            cur = QtWidgets.QTableWidgetItem()
            self.ui.durum_tablosu.setItem(row, 0, cur)
        cur.setText("BAŞARILI" if ok else "BEKLİYOR")
        cur.setTextAlignment(QtCore.Qt.AlignCenter)
        color = QtGui.QColor("#2e7d32") if ok else QtGui.QColor("#616161")  # yeşil / gri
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
            self.ground_thread.bytes_received.connect(self.forward_to_hakem)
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
            baud = int(self.ui.baudrate_list_hakem.currentText())
            self.hakem_thread = SerialReader(port, baud)
            # istersen hakemden geleni de loglamak için açık bırak
            self.hakem_thread.line_received.connect(lambda line: self.handle_line(line, source="TEKNOFEST"))
            self.hakem_thread.start()
            self.hakem_connected = True
            self.ui.hakem_station_connect.setText("KOPAR")
            self.ui.port_list_hakem.setEnabled(False)
            self.ui.baudrate_list_hakem.setEnabled(False)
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
            self.ui.baudrate_list_hakem.setEnabled(True)

    # === Satır işleme ===
    def handle_line(self, line: str, source: str):
        raw = line.strip()
        print(f"{source}> {raw}", flush=True)

        kv = self._parse_fields(raw)
        if not kv:
            return

        self._update_text_labels(kv)

    def _parse_fields(self, raw: str):
        tmp = raw.replace(",", " ").replace(";", " ")
        parts = [p for p in tmp.split() if p]
        kv = {}
        for p in parts:
            if "=" in p:
                k, v = p.split("=", 1)
            elif ":" in p:
                k, v = p.split(":", 1)
            else:
                continue
            kv[k.strip().lower()] = v.strip()
        return kv

    # === UI yazıları + eşiğe göre durumlar ===
    def _update_text_labels(self, kv):
        def get_float(*names):
            for n in names:
                if n in kv:
                    try:
                        return float(kv[n].replace(",", "."))
                    except:
                        pass
            return None

        # Roket GPS
        lat = get_float("lat", "latitude", "enlem", "gy_lat")
        lon = get_float("lon", "longitude", "boylam", "gy_lon")
        alt = get_float("alt", "altitude", "irtifa", "gps_alt", "gy_alt")

        if lat is not None:
            self.ui.enlem_info.setText(f"{lat:.6f}")
        if lon is not None:
            self.ui.boylam_info.setText(f"{lon:.6f}")
        if alt is not None:
            self.ui.GPS_irtifa_info.setText(f"{alt:.2f} m")
            # Görev yükü irtifa etiketi (ilk tab) da güncellensin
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
        if gy_lat is not None:
            self.ui.Gorev_yuku_enlem_info.setText(f"{gy_lat:.6f}")
        if gy_lon is not None:
            self.ui.label_6.setText(f"{gy_lon:.6f}")

        # Jiroskop metinleri
        yaw = get_float("yaw")
        pitch = get_float("pitch")
        roll = get_float("roll")
        if yaw is not None:
            self.lbl_yaw.setText(f"{yaw:.1f}")
        if pitch is not None:
            self.lbl_pitch.setText(f"{pitch:.1f}")
        if roll is not None:
            self.lbl_roll.setText(f"{roll:.1f}")

        # İvme metinleri
        ax = get_float("ax")
        ay = get_float("ay")
        az = get_float("az")
        if ax is not None:
            self.lbl_ax.setText(f"{ax:.3f}")
        if ay is not None:
            self.lbl_ay.setText(f"{ay:.3f}")
        if az is not None:
            self.lbl_az.setText(f"{az:.3f}")

    def _update_milestones(self, altitude: float):
        # Eşiği geçen her satır “BAŞARILI” olsun; progress bu sayıya göre güncellensin
        for i, thr in enumerate(self.milestone_thresholds):
            if not self.milestone_done[i] and altitude >= thr:
                self.milestone_done[i] = True
                self._set_table_status(i, True)
        self._update_progress_from_milestones()

    def forward_to_hakem(self, data: bytes):
        if self.hakem_connected and self.hakem_thread:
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
