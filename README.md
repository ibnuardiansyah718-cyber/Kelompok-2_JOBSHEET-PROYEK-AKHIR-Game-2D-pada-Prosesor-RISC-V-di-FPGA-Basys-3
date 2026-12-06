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
| 2 | Maulana Marsaa | 25090620005 |Integrasi game, build di Vivado dan pembuatan bitstream|
| 3 | Ahmad Khoir Mustajib | 25090620009 | Dokumentasi: screenshot, foto kegiatan, dan pengisian tabel hasil pengamatan dan penyusunan Laporan |
| 4 | Azalia Kayana Pasha | 25090620007 | Dokumentasi: screenshot, foto kegiatan, dan pengisian tabel hasil pengamatan dan Penyusunan Laporan  |

## 📸 Tampilan

<div align="center">

| Menu utama | Hangar (Pilihan Model Pesawat) |
|:--:|:--:|
| <img src="Menu%20Utama.png" width="360" alt="Menu utama"> | <img src="Hangar.png" width="360" alt="Hangar"> |

| Mode Classic | Mode Boss Rush |
|:--:|:--:|
| <img src="Mode%20Classic.png" width="360" alt="Classic"> | <img src="Boss%20Rush.png" width="360" alt="Boss Rush"> |

| Power-up dan Ulti | Jeda |
|:--:|:--:|
| <img src="Ulti.png" width="360" alt="Ulti"> | <img src="Pause.png" width="360" alt="Jeda"> |

|**Victory** |**Game Over** |
|:--:|:--:|
| <img src="Victory.png" width="360" alt="Victory"> | <img src="Game_Over.png" width="360" alt="Game Over"> |

</div>

## ✨ Fitur - Fitur Yang Ada di Game

<table>
<tr>
<td width="50%" valign="top">

### Fitur Wajib 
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

### Model Pesawat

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

| Pengukuran | Harapan | Simulasi |**
|---|--:|--:|--:|
| Loop ALU, 200 iterasi | 800 | **800** ✅ | 
| Loop load, 200 iterasi | 1.400 | **1.400** ✅ | 
| Satu frame VGA | 420.000 | **419.998** ✅ | 
| **Satu frame total (maks, bermain)** | ≤ 420.000 | **420.000**| 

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

## Referensi

- S. Harris & D. Harris, *Digital Design and Computer Architecture: RISC-V Edition*, 2021 (Bab 6, 7, 9).
- F. Bruno, *FPGA Programming for Beginners*, 2021 (Bab 9 VGA, Bab 10 keyboard).
- Digilent, *Basys 3 Reference Manual*.

</details>
