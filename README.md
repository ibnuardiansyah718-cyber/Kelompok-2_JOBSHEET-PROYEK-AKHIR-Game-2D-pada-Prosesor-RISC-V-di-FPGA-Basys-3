<div align="center">

# 🚀 SPACE RV32

### Game 2D pada Prosesor RISC-V (RV32I) di FPGA Basys 3

![RISC-V](https://img.shields.io/badge/ISA-RISC--V%20RV32I-283272?style=for-the-badge)
![FPGA](https://img.shields.io/badge/FPGA-Basys%203%20(Artix--7)-0A7E8C?style=for-the-badge)
![Vivado](https://img.shields.io/badge/Vivado-2026.1-D9534F?style=for-the-badge)
![Clock](https://img.shields.io/badge/Clock-25%20MHz-6C757D?style=for-the-badge)
![Tampilan](https://img.shields.io/badge/VGA-640%C3%97480%20%4060%20Hz-2E8B57?style=for-the-badge)

**Proyek Akhir Mata Kuliah Sistem Tertanam**
Program Studi Sarjana Terapan Teknik Elektronika · Fakultas Vokasi · Universitas Negeri Yogyakarta
Semester Gasal 2026/2027

**Kelas C1 · Kelompok 02**

[🎬 Video Demo](LINK_YOUTUBE_DI_SINI) · [📊 Laporan Timing](release/timing_summary.txt) · [📈 Utilisasi FPGA](release/utilization.txt)

<br>

<img src="Menu%20Utama.png" width="30%" alt="Menu utama">&nbsp;
<img src="Mode%20Classic.png" width="30%" alt="Bermain">&nbsp;

</div>

---

## 👥 Anggota Kelompok

| No | Nama | NIM | Peran |
|:--:|---|:--:|---|
| 1 | Ibnu Fikri Ardiansyah | 25090620001 | Integrasi game, build di Vivado dan pembuatan bitstream,  Pengujian di Board Basys 3,Pengelolaan Repositori GitHub |
| 2 | Maulana Marsaa | 25090620005 |Integrasi game, build di Vivado dan pembuatan bitstream, Pengujian di Board Basys 3 |
| 3 | Ahmad Khoir Mustajib | 25090620009 | Dokumentasi: screenshot, foto kegiatan, dan pengisian tabel hasil pengamatan dan penyusunan Laporan |
| 4 | Azalia Kayana Pasha | 25090620007 | Dokumentasi: screenshot, foto kegiatan, dan pengisian tabel hasil pengamatan dan Penyusunan Laporan  |
 Pengujian fitur game (mode, pesawat, power-up, boss) dan persiapan presentasi |
## 📸 Tampilan

<div align="center">

| Menu utama | Hangar (pilih pesawat) |
|:--:|:--:|
| <img src="Menu%20Utama.png" width="360" alt="Menu utama"> | <img src="Hangar.png" width="360" alt="Hangar"> |

| Mode Classic | Mode Boss Rush |
|:--:|:--:|
| <img src="Mode%20Classic.png" width="360" alt="Classic"> | <img src="Boss%20Rush.png" width="360" alt="Boss Rush"> |

| Power-up dan Ulti | Jeda |
|:--:|:--:|
| <img src="Ulti.png" width="360" alt="Ulti"> | <img src="Pause.png" width="360" alt="Jeda"> |

| Victory |
|:--:|
| <img src="Victory.png" width="360" alt="Victory"> |

| Game Over |
|:--:|
| <img src="Victory.png" width="360" alt="Victory"> |

</div>

## ✨ Fitur

<table>
<tr>
<td width="50%" valign="top">

### Fitur wajib
- 🎮 Kontrol keyboard: **panah** atau **WASD** untuk gerak, **Spasi** untuk menembak
- ⏱️ Gerak sinkron **60 FPS** lewat `wait_vsync()`
- 👾 **3 baris × 7 musuh** bergerak berbaris kiri-kanan dan **turun saat menyentuh tepi**
- 💥 Peluru menghancurkan musuh dan menambah skor
- 🔢 Skor di layar **VGA** dan **7-segment**
- ☠️ Kalah bila nyawa habis atau musuh mencapai garis perisai; menang bila semua musuh hancur
- 🔁 Main lagi tanpa reset board

</td>
<td width="50%" valign="top">

### Pengembangan dan bonus
- 🧭 Menu utama, **Hangar** pemilihan pesawat dan warna, layar jeda, layar game over dan victory
- 🎚️ 3 mode: **Classic** (5 gelombang), **Boss Rush** (3 boss), **Survival** (tanpa akhir)
- 🛩️ 3 pesawat dengan **ulti berbeda** (VIPER, STRIKER, TITAN) + pesawat rahasia GALAGA-X
- 🔫 Musuh **menembak balik** secara acak, boss menembak tiga peluru menyebar
- 🛡️ **3 perisai** yang bisa hancur, meteor jatuh, dan 5 jenis **power-up**
- 🔥 **Combo** skor hingga ×4, bar energi ulti, UFO misterius
- 👾 Sprite musuh berbeda per baris dengan **animasi 2 frame**
- ❤️ Nyawa, skor tertinggi, **LED** menunjukkan nyawa, mode, dan energi ulti
- 🕹️ Easter egg **Konami Code**

</td>
</tr>
</table>

### Mode permainan

| Mode | Isi |
|------|-----|
| **Classic** | 21 musuh per gelombang, 5 gelombang. Menang bila gelombang ke-5 selesai |
| **Boss Rush** | 3 stage melawan kapal induk. Nyawa boss 32, 64, lalu 128, dan makin cepat tiap stage |
| **Survival** | Gelombang tanpa akhir. Meteor lebih banyak (maks. 5), lebih sering dan lebih cepat, perisai dibatasi lebih lemah |

Tingkat kesulitan: **Santai**, **Normal**, **Ganas**. Pengaturan ini memengaruhi frekuensi tembakan musuh, jarak waktu meteor, dan kecepatan formasi.

### Pesawat

| Pesawat | Ciri | Ulti |
|---------|------|------|
| **VIPER** | Seimbang, perisai 6 | Fire Volley: tiga bola api |
| **STRIKER** | Cepat, tembakan cepat, perisai 4 | Meteor Rain: hujan meteor berapi |
| **TITAN** | Lebih lambat, 4 nyawa, perisai 8 | Inferno Beam: semburan api lurus + memulihkan perisai |
| **GALAGA-X** | Rahasia (Konami Code): tembakan kembar, 4 nyawa, energi ulti penuh | Galaxy Swarm: lima bola api menyebar |

### Musuh, rintangan, dan power-up

- **Formasi musuh** punya 3 bentuk sprite (UFO, kepiting, drone). Poin per musuh: baris atas 3, tengah 2, bawah 1.
- **Meteor** jatuh dari atas, dapat ditembak, dan merusak perisai.
- **UFO misterius** melintas di atas layar: 20 poin dan sebuah power-up bila tertembak.
- **Combo** menghancurkan musuh beruntun melipatgandakan skor hingga ×4. **Ulti** aktif 3 detik, membuat pesawat kebal, dan membersihkan peluru musuh serta meteor.

| Kapsul | Efek |
|--------|------|
| **D** (kuning) | Tembakan ganda, 7 detik |
| **R** (oranye) | Rapid fire, 7 detik |
| **S** (cyan) | Memulihkan semua perisai |
| **H** (hijau) | Menambah 1 nyawa (bila penuh: +15 skor) |
| **U** (ungu) | Menambah energi ulti +40 |

## 🎹 Kontrol

| Layar | Tombol |
|---|---|
| **Menu** | `A/D` atau `←/→` pilih mode · `W/S` atau `↑/↓` pilih kesulitan · `C` Hangar · `Enter`/`Spasi` mulai |
| **Hangar** | `A/D` atau `←/→` ganti pesawat · `W/S` atau `↑/↓` ganti warna · `Enter`/`Spasi` terbang · `Esc` kembali |
| **Bermain** | `WASD` atau `↑↓←→` gerak · `Spasi` tembak (tahan = terus menembak) · `Spasi`+`Enter` bersamaan = Ulti (bila bar penuh) · `P`/`Esc` jeda |
| **Jeda** | `P`/`Enter`/`Spasi` lanjut · `Esc` menu |
| **Game over / Victory** | `Enter`/`Spasi` main lagi · `Esc` menu |
| **Board Basys 3** | `btnU/D/L/R` = panah · `btnC` = Enter/Spasi · **`SW15` atas = reset, bawah = jalan** |

Konami Code di menu (`↑ ↑ ↓ ↓ ← → ← →`) membuka **1981 Retro Mode** dan pesawat GALAGA-X.

### Indikator di board

| Perangkat | Isi |
|-----------|-----|
| **VGA** | Skor, gelombang/stage, kombo, bar ulti, nyawa (ikon hati) |
| **7-segment** | Dua digit kiri: nomor gelombang. Dua digit kanan: skor (ditampilkan maks. 99) |
| **LED0–3** | Sisa nyawa |
| **LED4–5** | Mode permainan |
| **LED6 / LED7** | Rapid fire / tembakan ganda aktif |
| **LED8–11** | Berkedip saat ulti aktif |
| **LED12–15** | Isi energi ulti (berkedip semua saat penuh) |

<details>
<summary><b>Alur layar game (state machine)</b></summary>

```mermaid
stateDiagram-v2
    [*] --> MENU
    MENU --> HANGAR: C
    HANGAR --> MENU: Esc
    MENU --> PLAY: Enter / Spasi
    HANGAR --> PLAY: Enter / Spasi
    PLAY --> PAUSE: P / Esc
    PAUSE --> PLAY: P / Enter / Spasi
    PAUSE --> MENU: Esc
    PLAY --> GAMEOVER: nyawa habis / musuh mencapai perisai
    PLAY --> VICTORY: Classic gelombang 5 / boss ke-3 kalah
    GAMEOVER --> PLAY: Enter / Spasi
    GAMEOVER --> MENU: Esc
    VICTORY --> PLAY: Enter / Spasi
    VICTORY --> MENU: Esc
```

Di kode, GAMEOVER dan VICTORY adalah satu state (`ST_GAMEOVER`) dengan penanda `victory`.

</details>

## 🛠️ Cara Build

Perintah dijalankan dari terminal **MSYS2 UCRT64** (Windows) di folder repositori.

**1. Uji cepat di laptop** (SDL2; `F12` = screenshot)
```bash
make pc APP=game
```

**2. Compile untuk RISC-V**
```bash
make rv APP=game
```

**3. Bitstream di Vivado 2026.1** (Window → Tcl Console, gunakan `/`)
```tcl
cd C:/Proyek_Kelompok 2/rv32-game-kit
source hw/vivado/create_project.tcl
source hw/vivado/build_bitstream.tcl
```

**4. Program board:** Hardware Manager → Auto Connect → Program Device → `release/rv32_game.bit`, lalu turunkan **SW15**.

> Setiap kali `game.c` berubah: ulangi `make rv APP=game`, lalu Generate Bitstream lagi. Program + data harus di bawah batas **28 KB** (4 KB sisanya untuk stack).
>
> Simulasi SoC dengan GHDL (opsional): `make sim APP=game FRAMES=3`

## 🧠 Arsitektur SoC

```mermaid
flowchart LR
    CPU["Inti RV32I<br/>multi-cycle, 25 MHz"] <--> BUS{{"Bus MMIO"}}
    BUS <--> MEM["Memori utama<br/>32 KB (8 RAMB36)"]
    BUS <--> FB["Framebuffer 160×120<br/>RGB332 (8 RAMB36)"]
    FB --> VGA["VGA 640×480 @ 60 Hz"]
    KB["Keyboard USB<br/>(PS/2 lewat PIC24)"] --> BUS
    BUS --> SEG["7-segment · LED"]
    BUS <--> TIM["⏲️ Timer siklus 32 bit<br/>0x2000_0020"]
    BUS <--> MISC["FRAME · RAND · BTN · SW"]
```

## ⏲️ Tugas Hardware: Periferal Timer Siklus

Penghitung siklus clock **32 bit** yang dapat dibaca CPU, dipakai mengukur waktu eksekusi game. Naik 1 per siklus (25 MHz → 1 hitungan = 40 ns). Membaca alamat `0x2000_0020` memberi nilai hitungan; menulis apa saja menolkannya.

| Berkas | Fungsi |
|---|---|
| `hw/periph/cycle_timer.vhd` | Penghitung 32 bit |
| `hw/top/soc.vhd` | Dekoder MMIO baca/tulis di `0x2000_0020` |
| `hw/sim/tb_timer.vhd` | Testbench unit (`make simtimer`): reset, hitung, nolkan, luapan, 25.000 siklus = 1 ms |
| `sw/common/hal.h` · `sw/hal_rv.c` · `sw/hal_pc.c` | `cycle_count()` dan `cycle_reset()` |
| `sw/timer_test/` | Uji di inti RISC-V: loop ALU 4 siklus/iterasi, loop load 7 siklus/iterasi, reset, 1 frame VGA = 420.000 siklus |
| `sw/game_profile/` | Mengukur siklus `game_input`, `game_update`, `game_draw` pada game yang berjalan |

### Hasil pengukuran

Tiga baris pertama diukur lewat simulasi GHDL pada inti RISC-V. Baris profil game diisi dari hasil pengukuran game ini di Basys 3.

| Pengukuran | Harapan | Simulasi | Board |
|---|--:|--:|--:|
| Loop ALU, 200 iterasi | 800 | **800** ✅ | [isi] |
| Loop load, 200 iterasi | 1.400 | **1.400** ✅ | [isi] |
| Satu frame VGA | 420.000 | **419.998** ✅ | [isi] |
| `game_input` (maks) | | | [isi] |
| `game_update` (maks) | | | [isi] |
| `game_draw` (maks) | | | [isi] |
| **Satu frame total (maks, bermain)** | ≤ 420.000 | | [isi] |

## 📊 Sumber Daya FPGA

Dari `release/utilization.txt` dan `release/timing_summary.txt` (xc7a35tcpg236-1):

| Sumber daya | Terpakai | Tersedia | Persentase |
|---|--:|--:|--:|
| Slice LUT | 1.713 | 20.800 | 8,24% |
| Slice Register (FF) | 650 | 41.600 | 1,56% |
| Block RAM Tile | 16 | 50 | 32,00% |
| DSP | 0 | 90 | 0% |
| **WNS** | **+21,364 ns** | | timing terpenuhi di 25 MHz |

Timer menambah hanya **+14 LUT dan +32 FF** (sebesar lebar penghitung). Block RAM: memori utama 8 RAMB36, framebuffer 8 RAMB36.

## ⚙️ Catatan Teknis RISC-V

- **Memory-mapped I/O.** Game hanya berinteraksi dengan hardware lewat fungsi HAL: framebuffer (`0x1000_0000`), tombol keyboard, LED, 7-segment, penghitung frame (60 Hz), dan LFSR untuk angka acak.
- **Tanpa kali/bagi variabel.** RV32I tidak punya instruksi kali dan bagi, jadi logika game memakai geser bit (`<<`, `>>`) dan penjumlahan. Hasil pemeriksaan `build/game.lst`: pemanggilan `__mulsi3`, `__divsi3`, `__modsi3`, `__udivsi3`, dan `__umodsi3` hanya berasal dari fungsi bawaan kit (`score_show`, `fb_number`, `fb_text_width`), tidak ada dari logika game.
- **Dirty rectangle.** `fb_clear()` hanya dipakai saat pindah layar. Selama bermain, hanya objek yang berubah yang dihapus dan digambar ulang, supaya layar tidak berkedip.
- **Memori.** Program 22.988 byte (**70% dari 32 KB**), dengan segmen `.bss` 1.156 byte (total program + data 24.144 byte), di bawah batas sekitar 28 KB.
- Data game disimpan dalam array struct (musuh, peluru, meteor, power-up, partikel) pada variabel statis.

## 📁 Struktur Repositori

```
hw/              VHDL: inti RV32I, memori, periferal, SoC, testbench, skrip Vivado
sw/game/         game.c (SPACE RV32)
sw/common/       HAL, font, gfx, libmini
sw/timer_test/   uji periferal timer
sw/game_profile/ profil siklus game
release/         rv32_game.bit, utilization.txt, timing_summary.txt
docs/            screenshot game
```

## 🤖 Pengungkapan Penggunaan AI dan Sumber

- Kode awal: **RV32 Game Kit** dari dosen pengampu (Faris Yusuf Baktiar, M.Cs.).
- Alat bantu AI yang dipakai kelompok:

| Alat bantu AI | Dipakai untuk |
|---|---|
| **Claude (Anthropic)** | Memandu langkah kerja proyek (instalasi tools, repositori GitHub, Vivado, pembuatan bitstream, pemecahan masalah); memeriksa hasil build dan pemanggilan perkalian/pembagian software; menyusun naskah presentasi dan README. Untuk tugas hardware: merancang dan menguji periferal timer (`cycle_timer.vhd`, `tb_timer.vhd`, `timer_test`, `game_profile`) |
| **[isi nama alat AI]** | **[isi: bagian `sw/game/game.c` (SPACE RV32) yang dibuat dengan bantuan alat ini, mis. kerangka, mode, hangar, boss]** |

- Seluruh keluaran AI dijalankan dan diuji oleh kelompok (di laptop dan di board) sebelum dipakai.
- Tidak ada kode yang disalin dari kelompok lain.

---

<div align="center">

Dibuat untuk Mata Kuliah **Sistem Tertanam** · Prodi D4 Teknik Elektronika · FV UNY

</div>

---

<details>
<summary><b>📘 README bawaan RV32 Game Kit (referensi)</b></summary>

# RV32 Game Kit — Game 2D pada Prosesor RISC-V di FPGA Basys 3

Kit awal Proyek Akhir **Sistem Tertanam**, Sarjana Terapan Teknik Elektronika FV UNY,
semester gasal 2026/2027. Dosen pengampu: Faris Yusuf Baktiar, M.Cs.

Kit ini berisi **SoC RISC-V lengkap** (prosesor RV32I, memori, VGA, keyboard PS/2,
7-segment) dan **pustaka C** untuk membuat game. Semua bagian sudah diuji di
simulasi. Tugas kelompok: membuat game di `sw/game/game.c`, mengembangkan
antarmukanya, dan mengerjakan satu tugas hardware RISC-V.

## 1. Struktur folder

```
rv32-game-kit/
├── hw/                         Hardware (VHDL)
│   ├── core/                   rv_pkg, alu, regfile, rv32i_core (prosesor)
│   ├── mem/                    main_mem (32 KB), fb_mem (framebuffer), program_init (otomatis)
│   ├── periph/                 vga_fb, ps2_rx, key_state, seg7_hex
│   ├── top/                    soc (bus MMIO), top_basys3, basys3.xdc
│   ├── sim/                    tb_soc (testbench + "kamera" VGA)
│   └── vivado/                 create_project.tcl, build_bitstream.tcl
├── sw/                         Software (C)
│   ├── common/                 hal.h, keys.h, gfx.c, font.h, libmini.c, crt0.S, link.ld
│   ├── hal_rv.c                HAL untuk FPGA (memory-mapped I/O)
│   ├── hal_pc.c                HAL untuk laptop (SDL2)
│   ├── demo/                   demo bola memantul + uji keyboard
│   ├── selftest/               uji instruksi prosesor
│   └── game/                   KERANGKA GAME — diisi kelompok
├── tools/                      bin2vhd.py, ppm2png.py, gen_font.py
├── release/                    bitstream & laporan Vivado untuk pengumpulan
└── Makefile
```

## 2. Mulai cepat

Semua perintah dijalankan dari folder repositori (Windows: terminal **MSYS2 UCRT64**).

### a. Jalankan di laptop (paling cepat untuk mengembangkan game)

```bash
make pc                 # demo
make pc APP=selftest    # uji prosesor versi PC
make pc APP=game        # game kelompok
```

Muncul jendela 640×480. Tekan **F12** untuk menyimpan tangkapan layar `screenshot.ppm`
(ubah ke PNG: `python3 tools/ppm2png.py screenshot.ppm screenshot.png`).

### b. Jalankan di FPGA Basys 3

1. Compile program untuk RISC-V:
   ```bash
   make rv APP=demo
   ```
   Perintah ini menulis `hw/mem/program_init.vhd` (isi awal memori) dan
   `build/demo.lst` (hasil disassembly — berguna untuk laporan).
   Pengguna Ubuntu yang memakai compiler dari apt: `make rv CROSS=riscv64-unknown-elf-`.
2. **Sekali saja**, buat proyek Vivado. Di Vivado 2026.1 buka *Window → Tcl Console*:
   ```tcl
   cd C:/lokasi/rv32-game-kit
   source hw/vivado/create_project.tcl
   ```
3. Klik **Generate Bitstream** (atau `source hw/vivado/build_bitstream.tcl`, yang juga
   menyalin bitstream dan laporan pemakaian sumber daya ke `release/`).
4. *Open Hardware Manager → Auto Connect → Program Device*.
5. Pastikan **SW15 di posisi bawah** (SW15 atas = prosesor ditahan reset).

Setiap kali kode C berubah: ulangi `make rv`, lalu Generate Bitstream lagi.

### c. Simulasi (opsional, butuh GHDL)

```bash
make sim APP=demo FRAMES=3
```

Testbench menjalankan program di prosesor, mengirim tombol **W** lewat protokol PS/2,
lalu menyimpan tampilan VGA frame ke-3 sebagai `build/frame.png`. Simulasi juga bisa
dijalankan di Vivado (*Run Simulation*, top `tb_soc`); satu frame = 16,8 ms waktu simulasi.

## 3. Kontrol di board

| Kontrol | Fungsi |
| --- | --- |
| SW15 | atas = reset, bawah = jalan |
| btnU / btnD / btnL / btnR | sama dengan tombol panah keyboard |
| btnC | sama dengan Enter dan Spasi |
| LED15 | menyala bila prosesor berhenti (instruksi tak dikenal / `ecall`) |
| 7-segment | diatur program (`score_show`, `seg7_hex`) |
| Port USB (J2) | keyboard |
| Port VGA | monitor |

## 4. Peta memori

| Alamat | Isi | Akses |
| --- | --- | --- |
| `0x0000_0000`–`0x0000_7FFF` | Memori utama 32 KB: program, data, stack | baca/tulis |
| `0x1000_0000`–`0x1000_4AFF` | Framebuffer 160×120, 1 byte/piksel RGB332 | baca/tulis |
| `0x2000_0000` | BTN: bit 0–4 = U, D, L, R, C | baca |
| `0x2000_0004` | SW: 16 sakelar | baca |
| `0x2000_0008` | LED: 16 LED | tulis |
| `0x2000_000C` | SEG7: 4 digit heksa | tulis |
| `0x2000_0010` | FRAME: naik 1 setiap frame (60 Hz) | baca |
| `0x2000_0014` | RAND: LFSR 16 bit | baca |
| `0x2000_0018` | KEYEVT: event keyboard terakhir | baca |
| `0x2000_0100`–`0x2000_011C` | KEYS: 256 bit status tombol | baca |

Piksel (x, y) berada di `0x1000_0000 + y*160 + x`. Warna RGB332: `rrrgggbb`
(0x00 hitam, 0xFF putih, 0xE0 merah, 0x1C hijau, 0x03 biru).

## 5. Fungsi HAL (`sw/common/hal.h`)

| Fungsi | Keterangan |
| --- | --- |
| `hal_init()` | panggil sekali di awal `main()` |
| `wait_vsync()` | tunggu frame berikutnya (60 FPS) dan perbarui status tombol |
| `frame_count()`, `rand16()` | penghitung frame, angka acak 0–65535 |
| `fb_clear(c)`, `fb_pixel(x,y,c)`, `fb_get(x,y)` | layar dan piksel |
| `fb_rect(x,y,w,h,c)`, `fb_frame(x,y,w,h,c)` | kotak terisi dan garis tepi |
| `fb_sprite(x,y,rows,w,h,c)` | gambar 1 bit (lebar ≤ 8) |
| `fb_text(x,y,s,c)`, `fb_text_big(x,y,s,c,skala)` | teks font 3×5 (sel 4×6) |
| `fb_text_width(s,skala)` | lebar teks, untuk menengahkan judul |
| `fb_number(x,y,n,c)`, `fb_hex(x,y,v,digit,c)` | angka desimal / heksa |
| `key_down(k)` | 1 selama tombol ditekan (`KEY_W`, `KEY_UP`, …, lihat `keys.h`) |
| `key_pressed(k)` | 1 hanya pada frame tombol mulai ditekan (untuk menu) |
| `score_show(a,b)` | dua skor desimal 0–99 di 7-segment |
| `led_set(v)`, `sw_read()`, `seg7_hex(v)` | LED, sakelar, 7-segment heksa |

## 6. Tips membuat game

- **Kembangkan di laptop dulu** (`make pc APP=game`), baru uji di board.
- **Jangan `fb_clear()` setiap frame.** Framebuffer langsung tampil ke monitor, jadi
  menghapus seluruh layar membuat gambar berkedip. Hapus objek di posisi lamanya,
  lalu gambar di posisi baru (lihat `sw/demo/demo.c`).
- **RV32I tidak punya instruksi kali/bagi.** `*`, `/`, `%` dengan variabel dihitung oleh
  `libmini.c` (lambat). Gunakan geser (`x << 2` = `x * 4`) bila bisa.
  Perkalian dengan konstanta (mis. `y * 160`) sudah diubah compiler menjadi geser.
- Gunakan **fixed-point** untuk gerak halus: simpan posisi ×16, tampilkan `pos >> 4`.
- Tidak ada `printf`, `malloc`, atau pustaka standar C. Gunakan array statis.
- Batas memori: program + data maksimum ~28 KB (4 KB untuk stack).

## 7. Titik pengembangan hardware

Cari komentar `[PENGEMBANGAN]` di kode VHDL:

| Tugas | File yang diubah |
| --- | --- |
| Ekstensi M (`mul`, `div`, `rem`) | `rv_pkg.vhd`, `alu.vhd`, `rv32i_core.vhd`; compile dengan `make rv MARCH=rv32im`; uji dengan `APP=selftest` |
| Periferal baru (suara PWM, timer) | `soc.vhd` (alamat `0x2000_0020` ke atas), `top_basys3.vhd`, `basys3.xdc`, `hal.h`, `hal_rv.c`, `hal_pc.c` |
| Instruksi kustom | opcode `OPC_CUSTOM0` di `rv32i_core.vhd`; panggil dari C dengan `asm volatile(".insn r 0x0B, ...")` |
| Framebuffer 1 bit/piksel atau double buffer | `fb_mem.vhd`, `vga_fb.vhd`, `gfx.c` |

## 8. Mengatasi masalah

| Gejala | Penyebab / solusi |
| --- | --- |
| Layar hitam, LED15 mati | SW15 masih di atas (reset). Turunkan SW15. |
| LED15 menyala | Prosesor menemui instruksi tak dikenal. Periksa `MARCH` (harus `rv32i` kecuali ekstensi M sudah dibuat). |
| Monitor "No signal" | Periksa kabel VGA; coba monitor lain. |
| Tombol tidak terbaca di board | Keyboard tidak kompatibel dengan chip USB→PS/2 Basys 3. Lihat angka EVENT di demo: bila tidak berubah saat ditekan, ganti keyboard (keyboard sederhana/lama lebih mudah dikenali). Tombol board tetap bisa dipakai. |
| `riscv-none-elf-gcc: command not found` | Folder `bin` xPack belum masuk PATH (lihat jobsheet). |
| `sdl2-config: command not found` | Windows: gunakan terminal **MSYS2 UCRT64**, bukan MSYS. Linux: `sudo apt install libsdl2-dev`. |
| Program terlalu besar | Pesan dari linker: kurangi data/array besar. |

## 9. Referensi

- S. Harris & D. Harris, *Digital Design and Computer Architecture: RISC-V Edition*, 2021 (Bab 6, 7, 9).
- F. Bruno, *FPGA Programming for Beginners*, 2021 (Bab 9 VGA, Bab 10 keyboard).
- Digilent, *Basys 3 Reference Manual*.

</details>
