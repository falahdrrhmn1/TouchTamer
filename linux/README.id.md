<p align="center">
  <img src="../assets/icon.png" width="96" alt="Ikon TouchTamer">
</p>

<h1 align="center">TouchTamer untuk Linux</h1>

<p align="center">
  Gestur touchpad dan shortcut jendela yang sama dengan versi Windows, untuk desktop Linux di X11.
</p>

<p align="center">
  <a href="README.md">English</a> · <b>Bahasa Indonesia</b>
</p>

---

TouchTamer untuk Linux adalah program C kecil yang berjalan di latar belakang. Ia membaca touchpad secara langsung, jadi gesturnya bekerja sama di semua aplikasi.

| Yang kamu mau | Caranya |
|---|---|
| Ubah **kecerahan** | Tahan `Ctrl`+`Shift`, lalu geser **2 jari** naik/turun di **separuh kiri** touchpad |
| Ubah **volume** | Tahan `Ctrl`+`Shift`, lalu geser **2 jari** naik/turun di **separuh kanan** touchpad |
| **Pindahkan jendela** | Arahkan kursor ke jendela, lalu geser dengan **5 jari** |
| Ubah **ukuran jendela** | `Alt`+`Atas` dan `Alt`+`Bawah` |
| Ubah **lebar jendela** | `Alt`+`Kanan` dan `Alt`+`Kiri` |
| Ketik **angka** di touchpad | Tahan `Ctrl`+`Shift`, lalu **ketuk** dengan **1 jari** (lihat [Tombol angka](#tombol-angka)) |
| **Kunci** mode angka | Tahan `Ctrl`+`Shift`, lalu **ketuk** dengan **2 jari**. Keluar dengan `Esc` atau `Enter` |

Memakai sekitar 7 MB memori dan hampir 0% CPU. Program tidur sampai touchpad atau shortcut dipakai: tanpa timer dan tanpa proses pembantu.

## Apakah jalan di komputerku?

> **Catatan:** baru diuji di Lenovo IdeaPad Flex 5 14ITL05 dengan Debian 13, XFCE, dan Compiz 0.8. Sistem lain seharusnya jalan bila memenuhi syarat di bawah. Kalau kamu mencoba, silakan [buka issue](https://github.com/falahdrrhmn1/TouchTamer/issues) dan ceritakan hasilnya.

| Yang dibutuhkan | Untuk |
|---|---|
| Sesi **X11** (Xorg) | Semuanya. Wayland belum didukung |
| Touchpad lewat **libinput** dengan nama berisi `Touchpad` | Gestur |
| Izin baca `/dev/input/event*` (umumnya diberikan ke pengguna yang login, atau masuk grup `input`) | Gestur |
| **systemd-logind** dan backlight layar bawaan | Kecerahan |
| **PulseAudio** atau **PipeWire** + `pipewire-pulse` | Volume |
| Window manager yang mengikuti EWMH (XFCE, Compiz, Openbox, ...) | Memindah dan mengubah ukuran jendela |

Shortcut `Alt`+panah tetap jalan tanpa touchpad.

## Pasang

1. Pasang alat build. Di Debian atau Ubuntu:

   ```sh
   sudo apt install build-essential pkg-config libgtk-3-dev libx11-dev libxi-dev libxtst-dev libxext-dev libcairo2-dev libpulse-dev
   ```

2. Build dan pasang:

   ```sh
   cd linux
   make
   sudo make install          # memasang touchtamer ke /usr/local/bin
   make autostart             # file setelan + jalan otomatis saat login (untuk user-mu)
   ```

3. Jalankan sekarang tanpa logout:

   ```sh
   touchtamer &
   ```

Hanya satu salinan yang bisa jalan. Menjalankannya lagi akan menampilkan pesan lalu keluar.

## Ubah setelan

Edit `~/.config/touchtamer/TouchTamer.ini`, lalu jalankan ulang (`pkill -x touchtamer; touchtamer &`). Setiap opsi dijelaskan di dalam file itu. Lihat apa yang dibaca TouchTamer tanpa menjalankannya: `touchtamer --check-config`.

## Tombol angka

Selama `Ctrl`+`Shift` ditahan, touchpad menjadi papan angka seperti telepon. Ketuk sekali dengan 1 jari:

```
┌───┬───┬───┐
│ 1 │ 2 │ 3 │
├───┼───┼───┤
│ 4 │ 5 │ 6 │
├───┼───┼───┤
│ 7 │ 8 │ 9 │
├───┼───┼───┤
│ . │ 0 │ ⌫ │   ⌫ = Backspace
└───┴───┴───┘
```

- Papan angka transparan kecil muncul di tengah bawah layar dan menyalakan angka yang diketuk.
- Aplikasi menerima angka biasa, bukan `Ctrl`+`Shift`+angka. Bisa mengetuk beberapa angka selama tombol ditahan.
- Hanya ketukan singkat yang dihitung. Geser 1 jari tetap menggerakkan kursor, geser 2 jari tetap mengatur kecerahan/volume.
- Selama mode angka aktif, tap-to-click dijeda supaya ketukan tidak menjadi klik, lalu kembali begitu tombol dilepas.

**Kunci:** tahan `Ctrl`+`Shift` lalu ketuk dengan **2 jari**. Tepi papan menjadi biru dan mode angka tetap aktif walau tombol dilepas. Keluar dengan `Esc` (tidak sampai ke aplikasi), `Enter` (terkirim ke aplikasi sekaligus keluar), atau ketuk 2 jari lagi. Kunci juga lepas sendiri setelah 2 menit tanpa ketukan. Matikan fitur ini dengan `numpad=0` di file setelan.

## Rasa kursor (opsional)

`extras/trackpad` hanya mengubah cara kursor mengikuti jari (kurva akselerasi libinput yang mulus: presisi saat pelan, meluncur jauh saat cepat, mirip trackpad MacBook). Tap, klik, gestur, dan scroll tidak berubah.

```sh
install -m755 extras/trackpad ~/.local/bin/trackpad
trackpad mac          # juga: mac-cepat, mac-pelan, asli (bawaan libinput), status
```

## Perilaku shortcut ukuran jendela

`Alt`+`Atas` membesarkan jendela aktif satu tingkat: 40%, 75%, 90%, 95% layar, lalu maximize. `Alt`+`Bawah` mundur satu tingkat. Tidak berputar: `Alt`+`Atas` saat maximize dan `Alt`+`Bawah` di 40% tidak melakukan apa-apa. Setiap tekan mengirim satu perubahan ukuran, jadi efek seperti jendela "jelly" (wobbly) Compiz hanya bergoyang sekali dengan halus. Terminal yang ukurannya bertingkat per karakter juga ditangani.

## Hapus

```sh
pkill -x touchtamer
cd linux && sudo make uninstall
rm -f ~/.config/autostart/touchtamer.desktop
rm -rf ~/.config/touchtamer ~/.cache/touchtamer   # opsional: setelan dan status
```

## Jika ada masalah

- **Gestur tidak jalan, shortcut jalan:** touchpad tidak ditemukan atau tidak bisa dibaca. Jalankan `touchtamer --check-config` dan pastikan user-mu bisa membaca `/dev/input/event*`.
- **Kecerahan tidak berubah:** logind butuh sesi aktif dan backlight di `/sys/class/backlight`.
- **Scroll tetap mati setelah crash:** jalankan TouchTamer lagi; setelan scroll dipulihkan dari `~/.cache/touchtamer/scroll-original`.
- **`Alt`+panah tidak berfungsi:** program lain sudah memakai tombol itu. Bebaskan, atau matikan shortcut di setelan.

## Privasi

TouchTamer hanya membaca posisi dan jumlah jari di touchpad. Tidak mencatat tombol, tidak menyimpan aktivitas, dan tidak pernah terhubung ke internet.
