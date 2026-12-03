<div align="center">

# ⚔️ Valmeryn2 — MMORPG Server & Client Repository

**Modernized Metin2 Infrastructure • C++20 / VS2026 (v145) • DirectX 9Ex • Multi-Language (12 Languages) • Custom Systems**

[![Platform](https://img.shields.io/badge/Platform-Windows%20(Win32)-0078D6?style=for-the-badge&logo=windows)](https://github.com/mxmatheus)
[![Compiler](https://img.shields.io/badge/Toolset-MSVC%20v145-5C2D91?style=for-the-badge&logo=visualstudio)](https://visualstudio.microsoft.com/)
[![Language](https://img.shields.io/badge/Core-C%2B%2B%20%7C%20Python%202.7%20%7C%20Lua-blue?style=for-the-badge)]()
[![Status](https://img.shields.io/badge/Status-Active%20Development-success?style=for-the-badge)]()

</div>

---

## 🧭 Mimari & Klasör Yapısı

```text
UltraMega Valmeryn2/
├── Client Source/          # İstemci C++ kaynak kodları (UserInterface, GameLib, EterLib...)
├── Server Source/          # Sunucu C++ kaynak kodları (game, db, common, libgame...)
├── Client/                 # İstemci çalışma dizini ve açık paket kaynakları
│   └── pack/
│       ├── root/           # Python arayüz & oyun mantığı
│       ├── locale/         # 12 dil yerelleştirme dosyaları (tr, en, de, fr, es, ...)
│       └── yw_ui/          # Özel UI görselleri (d:/ymir work/ui/)
├── Server/                 # Sunucu yapılandırması, proto, quest ve kanal ayarları
│   ├── db/                 # item_proto.txt, item_names.txt, mob_proto.txt
│   └── share/locale/europe/# quest/, dragon_soul_table.txt, locale_quest.txt
├── Tools/                  # Yardımcı araçlar
├── Baslat_Valmeryn2.bat    # Sunucu başlatma betiği
└── Kapat_Valmeryn2.bat     # Sunucu durdurma betiği
```

---

## ⚙️ Aktif Sistemler (`Locale_inc.h` & `service.h`)

### 🔥 Özel & Entegre Edilmiş Sistemler
| Sistem | Client (`Locale_inc.h`) | Server (`service.h`) | Açıklama / Kısayol |
| :--- | :---: | :---: | :--- |
| **Switchbot (Efsun Botu)** | `ENABLE_SWITCHBOT` | `ENABLE_SWITCHBOT` | **F5** ile açılır, K Envanteri destekli |
| **Auto Sell v2 (Dracarys)** | `__AUTO_SELL__` | `__AUTO_SELL__` | **F7 / F10** ile açılır, `Ctrl+Z+Sağ Tık` ile ekleme, 3+ efsun koruma |
| **Sandık Aynası (Chest Drop)** | `ENABLE_SHOW_CHEST_DROP` | `ENABLE_SHOW_CHEST_DROP` | `Alt + Sağ Tık` ile önizleme, **3 açımlık Gacha** sandık desteği |
| **Mob Drop Info v2** | `ENABLE_SEND_TARGET_INFO` | `__SEND_TARGET_INFO__` | Element güçleri, dirençler, drop listesi & `OutlineWindow` |
| **Large Dynamic Packet** | `ENABLE_LARGE_DYNAMIC_PACKET` | `ENABLE_LARGE_DYNAMIC_PACKET` | Büyük paket iletimi (Sandık Aynası / Drop) |
| **Windows Tema Uyumu** | `ENABLE_WIN_DARKMODE` | — | Windows koyu/açık tema uyumlu pencere başlığı |

### 🎨 Grafik, Atmosfer & FPS İyileştirmeleri
| Özellik | Kapsam | Açıklama |
| :--- | :--- | :--- |
| **DirectX 8 → DirectX 9Ex Yükseltmesi** | `EterLib`, `GameLib`, `SpeedTreeLib` | Tam `IDirect3DDevice9Ex` / `SM 3.0` (`vs_3_0` & `ps_3_0`) grafik hattı, donanımsal bellek yönetimi (`D3DPOOL_DEFAULT` / `D3DUSAGE_DYNAMIC`) ve yüksek kare hızı kararlılığı |
| **Prosedürel Atmosferik SkyBox** | `EterLib/SkyBox.cpp` | Rayleigh/Mie ufuk-tepe gradyanı, Samanyolu galaksi bandı, asenkron parıldayan yıldızlar, kayan yıldızlar, ay halosu ve rüzgarla akan tek katmanlı dinamik bulutlar (`vs_3_0` / `ps_3_0`) |
| **2 Katmanlı Gölge & Kalite** | `GameLib/MapOutdoorCharacterShadow.cpp` | Yakın (`Cascade 0`) ve Uzak (`Cascade 1`) katmanlı gölge haritası, uzak katman yenileme optimizasyonu ve gölge kalitesi kademeleri |
| **3D Yağmur & Saydam Gölet** | `GameLib/MapOutdoorRender.cpp` | Kamera yönüne odaklı geniş alan (`4500` birim) `GetHeight` rampa uyumlu 3D yağmur, zemin sıçramaları ve saydam gölet shader'ı |
| **Arazi Seam & Efekt Düzeltmeleri** | `GameLib/MapOutdoorRenderHTP.cpp`, `EffectLib` | Arazi splatting katmanlarında `D3DTADDRESS_CLAMP` ile blok birleşim çizgisi giderimi ve yaya/binek Hava Kılıcı/ekipman efektlerinin tam görünürlüğü |
| **Tek Çekirdek FPS & Minimap** | `EterLib/GrpDevice.cpp`, `PythonCharacterManager.cpp`, `root/uiminimap.py` | D3D9 cihaz kilidi (`D3DCREATE_MULTITHREADED`) optimizasyonu, kalabalık sahne deformasyon seyreltmesi ve minimap FPS sayacı |

### 🐉 Simya, Karakter & Ekipman
| Özellik | Define (Client / Server) | Durum |
| :--- | :--- | :---: |
| **Mitsi Simya + 7. Slot (Ametist)** | `ENABLE_DS_GRADE_MYTH` / `ENABLE_DS_7_SLOT` | ✅ Aktif (Görev olmadan direkt açık + aktifken tak/çıkar/yükselt korumalı) |
| **Simya Set Bonusu & Efsun Değişimi** | `ENABLE_DS_SET` / `ENABLE_DS_CHANGE_ATTR` | ✅ Aktif |
| **Yohara / Conqueror Level** | `ENABLE_CONQUEROR_LEVEL` / `__CONQUEROR_LEVEL__` | ✅ Aktif |
| **6. & 7. Efsun + 6.7.8. Skill** | `ENABLE_ATTR_6TH_7TH` / `ENABLE_678TH_SKILL` | ✅ Aktif |
| **Kuşak, Aura, Yansıtma & Tılsım** | `ENABLE_ACCE_COSTUME_SYSTEM`, `ENABLE_AURA_COSTUME_SYSTEM`, `ENABLE_CHANGE_LOOK_SYSTEM`, `ENABLE_PENDANT` | ✅ Aktif |
| **K Envanteri (Özel Envanter)** | `ENABLE_SPECIAL_INVENTORY_SYSTEM` / `__SPECIAL_INVENTORY_SYSTEM__` | ✅ Aktif (`K`) |
| **5. Karakter (Lycan / Wolfman)** | `ENABLE_WOLFMAN_CHARACTER` / `__WOLFMAN_CHARACTER__` | ✅ Aktif |
| **Gelişmiş Pet & Binek** | `ENABLE_GROWTH_PET_SYSTEM`, `ENABLE_RIDING_EXTENDED` | ✅ Aktif |

### 🏰 Zindanlar, Mini Oyunlar & Ticaret
| Özellik | Define | Durum |
| :--- | :--- | :---: |
| **Zindanlar** | `ENABLE_12ZI`, `ENABLE_GUILD_DRAGONLAIR_SYSTEM`, `ENABLE_SHIP_DEFENSE` (Hidra), `__SNOW_DUNGEON__`, `__MT_THUNDER_DUNGEON__`, `__DAWNMIST_DUNGEON__` | ✅ Aktif |
| **Mini Oyunlar** | `ENABLE_MINI_GAME_RUMI` (Okey), `ENABLE_MINI_GAME_YUTNORI`, `ENABLE_MINI_GAME_TREASURE_HUNT` (Hazine Avı) | ✅ Aktif |
| **Ticaret & Pazar** | `ENABLE_PREMIUM_PRIVATE_SHOP`, `ENABLE_MYSHOP_DECO`, `ENABLE_CHEQUE_SYSTEM` (Won), `ENABLE_GEM_SYSTEM` (Gaya) | ✅ Aktif |
| **Çoklu Dil Sistemi** | `ENABLE_MULTI_LANGUAGE_SYSTEM` (12 Dil) | ✅ Aktif |
| **Özel Setler & Ekipman** | **Cadılar Bayramı 2026** Kostüm/Silah/Kanat Seti (`40200–40207`, `41940–41941`, `45680–45681`, `86071–86074`) • **Yakut Zırhı** Lv.120 (`21410–21459`, `APPLY_RANDOM` 35/36) | ✅ Aktif |

---

## 🛠️ Derleme & Paketleme Notları

- **Visual Studio Toolset:** `v145` (`Release | Win32`)
  - **Server:** `Server Source\Source\game\src\game.vcxproj`
  - **Client:** `Client Source\M2Client.sln`
- **Paketleme (`Client\pack\`):**
  ```powershell
  .\PackMakerLite.exe --parallel --nolog -p root
  .\PackMakerLite.exe --parallel --nolog -p locale
  .\PackMakerLite.exe --parallel --nolog -p yw_ui
  .\PackMakerLite.exe --parallel --nolog -p yw_patch
  ```
- **Not:** `d:/ymir work/ui/` varlıkları `etc` yerine **`yw_ui`** paketinde tutulmaktadır.

---

## 🗺️ Yol Haritası & Planlananlar (TODO)

- [ ] **Ejderha Ametisti (`170000`–`175400`):** Türkçe isimlendirme ve official Wiki bonus/oran tablosunun güncellenmesi
- [ ] **Teovahdan & Binek Yansıtma:** Yeni bineklerin yansıtma kurallarının kontrolü ve testleri
- [ ] **Drop & Ekonomi Dengesi:** Slot/boss drop oranlarının oyun sonu dengesine göre ayarlanması
- [ ] **Mini Oyun & Etkinlikler:** `ENABLE_MINI_GAME_CATCH_KING` ve `ENABLE_FISHING_GAME` değerlendirmesi
- [ ] **UI / Kalite İyileştirmeleri:** `ENABLE_PASSIVE_ATTR` (Kalıntı Bonusu) ve `ENABLE_RANKING_SYSTEM` entegrasyon kararları

---

<div align="center">
<sub>Maintained by <b>mxmatheus</b> • Version controlled with Git & GitHub</sub>
</div>
