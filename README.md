# Simulasi Sistem Kontrol Level Air Otomatis

**Platform:** Wokwi  
**Mikrokontroler:** Arduino Uno  
**Sensor:** HC-SR04 (ultrasonik)  
**Output simulasi:** LED hijau sebagai indikator pompa

## Deskripsi
Proyek ini mensimulasikan pengendalian level air pada tangki menggunakan sensor ultrasonik HC-SR04. Sensor mengukur jarak dari bagian atas tangki ke permukaan air. Arduino mengubah jarak tersebut menjadi persentase ketinggian/isi air dan mengendalikan LED sebagai representasi pompa.

## Logika kontrol
- Level air **≤ 20%**: pompa ON (LED menyala).
- Level air **≥ 80%**: pompa OFF (LED mati).
- Level **>20% dan <80%**: status pompa sebelumnya dipertahankan (kontrol histeresis).
- Jika sensor gagal dibaca: pompa dimatikan sebagai kondisi aman.

## Susunan pin
| Komponen | Pin komponen | Arduino Uno |
|---|---|---|
| HC-SR04 | TRIG | D9 |
| HC-SR04 | ECHO | D10 |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |
| LED indikator pompa | Anoda melalui resistor 220 Ω | D7 |
| LED indikator pompa | Katoda | GND |

## Menjalankan simulasi di Wokwi
1. Buka https://wokwi.com/projects/new/arduino-uno.
2. Ganti isi `sketch.ino` bawaan dengan kode dari file `sketch.ino` pada repository ini.
3. Buka `diagram.json` di editor Wokwi (menu diagram / file project), lalu ganti isinya dengan `diagram.json` dari repository ini. Jika editor Wokwi yang digunakan tidak menyediakan penggantian file secara langsung, tambahkan komponen sesuai tabel pin di atas.
4. Klik tombol **Start Simulation**.
5. Buka **Serial Monitor** untuk melihat jarak, persentase level, dan status pompa.
6. Klik sensor HC-SR04 saat simulasi berjalan, lalu ubah nilai jarak (cm) untuk menguji kondisi. Gunakan jarak sekitar 24 cm untuk level rendah (pompa ON), 15 cm untuk level menengah, dan 5 cm untuk level tinggi (pompa OFF).

## Berkas
- `sketch.ino` — program Arduino.
- `diagram.json` — susunan komponen dan koneksi Wokwi.
- `laporan_proyek.docx` — laporan ringkas proyek.
- `dokumentasi/` — tempat menyimpan tangkapan layar hasil simulasi.

## Catatan batasan
LED digunakan sebagai indikator simulasi pompa, bukan untuk menggerakkan pompa air nyata. Untuk implementasi fisik diperlukan driver/relay yang sesuai, catu daya terpisah, proteksi listrik, dan pengujian keselamatan. Nilai tinggi tangki 30 cm merupakan asumsi simulasi dan perlu dikalibrasi untuk tangki sebenarnya.
