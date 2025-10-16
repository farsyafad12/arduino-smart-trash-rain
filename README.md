# ♻️ Proyek Pemilah Sampah Basah dan Tidak Basah Otomatis

Sistem ini menggunakan **Arduino Uno** untuk memilah jenis sampah berdasarkan kelembapan (basah atau tidak basah) menggunakan **Rain Sensor** dan **Infrared Sensor**. Hasil deteksi akan digerakkan oleh **Servo Motor**, serta ditampilkan melalui **lampu indikator** (Traffic Light) dan **buzzer** sebagai notifikasi suara.

---

## 🎯 Tujuan Proyek

Meningkatkan efisiensi pemilahan sampah di tahap awal dengan sistem otomatis, cocok untuk lingkungan rumah, sekolah, atau proyek edukasi berbasis IoT.

---

## 🛠️ Komponen yang Digunakan

| Komponen             | Jumlah | Keterangan                           |
|----------------------|--------|--------------------------------------|
| Arduino Uno R3       | 1      | Mikrocontroller utama                |
| Infrared Sensor      | 1      | Untuk deteksi keberadaan sampah      |
| Rain Sensor (digital)| 1      | Untuk mendeteksi kelembapan sampah   |
| Servo Motor MG90S    | 1      | Menggerakkan pemilah sampah          |
| LED Merah            | 1      | Indikator standby                    |
| LED Kuning           | 1      | Indikator proses deteksi             |
| LED Hijau            | 1      | Indikator proses selesai             |
| Buzzer               | 1      | Notifikasi bunyi                     |
| Breadboard & Kabel Jumper | - | Untuk koneksi ( Secukupnya )         |

---

## 🔌 Wiring Pada Board Arduino Uno

| Komponen        | Pin Arduino Uno |
|-----------------|-----------------|
| Infrared Sensor | 7               |
| Rain Sensor     | A0              |
| Servo Motor     | 8               |
| LED Merah       | 4               |
| LED Kuning      | 5               |
| LED Hijau       | 6               |
| Buzzer          | 3               |

---

## ⚙️ Cara Kerja Sistem

1. **Standby Mode**  
   - LED Hijau menyala menandakan sistem siap mendeteksi.

2. **Deteksi Sampah Masuk**  
   - Infrared sensor mendeteksi keberadaan sampah.
   - LED kuning menyala menandakan sistem sedang mendeteksi jenis sampah.

3. **Deteksi Basah atau Tidak**  
   - Rain sensor mendeteksi apakah sampah tersebut basah (nilai digital LOW) atau tidak basah (HIGH).

4. **Pemilahan Sampah**  
   - Jika basah → servo bergerak ke kiri (posisi Tergantung).  
   - Jika tidak basah → servo bergerak ke kanan (posisi Tergantung).

5. **Notifikasi Selesai**  
   - LED Merah menyala.
   - Buzzer berbunyi singkat sebagai tanda proses selesai.

6. **Reset Posisi**  
   - Servo kembali ke posisi tengah / Awal
   - LED kembali ke Hijau (standby).

---

## 📸 Sketsa Rangkaian

![Ilustrasi Rangkaian 1](image/1.png)
![Ilustrasi Rangkaian 2](image/2.png)

---

## 👨‍💻 Source Code

> File kode lengkap bisa kamu buka di `code.ino`  
> Jangan lupa install library `Servo.h` di Arduino IDE.

---

## 📢 Catatan Tambahan
- Sensor IR biasanya aktif saat **LOW** (logika terbalik).
- Pastikan sensor rain tidak terkena air berlebihan / terendam lama agar awet.

---

## 🤖 Rekomendasi Fitur Tambahan
- Bisa dikembangkan menggunakan komponen lainnya untuk kontrol penuh fitur

<i>Powered By FarSyaFad Tech 2025 | All Right Reserved | Created By Ahnaf Samih</i>

