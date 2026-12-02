export const CLASSES = [
  {
    id: 'savasci',
    name: 'Savaşçı',
    ko: '전사',
    paths: ['Bedensel', 'Zihinsel'],
    desc: 'Yakın dövüşte yüksek fiziksel hasar (Bedensel) veya sarsılmaz savunma ve alan kontrolü (Zihinsel) sunar. Hem PvM boss kesiminde hem de lonca savaşlarında ön safların vazgeçilmezidir.',
    stats: { 'Saldırı': 92, 'Savunma': 88, 'Hız': 75, 'Kontrol': 78 }
  },
  {
    id: 'ninja',
    name: 'Ninja',
    ko: '자객',
    paths: ['Yakın Dövüş', 'Okçu'],
    desc: 'Yüksek kritik vuruş, zehir/kanama ve ani patlama hasarıyla tekli hedefleri hızla eritir. Okçu uzmanlığıyla lonca savaşlarında menzilli baskı kurar.',
    stats: { 'Saldırı': 90, 'Savunma': 68, 'Hız': 96, 'Kontrol': 72 }
  },
  {
    id: 'sura',
    name: 'Sura',
    ko: '수라',
    paths: ['Büyülü Silah', 'Kara Büyü'],
    desc: 'Büyülü Silah ile zindanlarda ve metin farmında en yüksek sürdürülebilirliğe; Kara Büyü ile 1v1 düellolarda büyü delici üstünlüğüne ulaşır.',
    stats: { 'Saldırı': 89, 'Savunma': 84, 'Hız': 74, 'Kontrol': 86 }
  },
  {
    id: 'saman',
    name: 'Şaman',
    ko: '무당',
    paths: ['Ejderha Gücü', 'İyileştirme'],
    desc: 'Kritik, Kutsama ve İyileştirme destekleriyle grup zindanlarının (Meley, Hidra, Zodyak) temel taşıdır; yüksek büyü saldırısıyla rakipleri şaşırtır.',
    stats: { 'Saldırı': 82, 'Savunma': 74, 'Hız': 80, 'Kontrol': 94 }
  },
  {
    id: 'lycan',
    name: 'Lycan',
    ko: '수인',
    paths: ['İçgüdü'],
    desc: 'Kurt pençesiyle yüksek saldırı hızı, kanama etkisi ve Kırmızı Kurt Ruhu güçlendirmesiyle hem farmda hem PvP arenasında agresif bir güçtür.',
    stats: { 'Saldırı': 94, 'Savunma': 76, 'Hız': 90, 'Kontrol': 70 }
  }
];

export const EQUIP_TYPES = [
  { id: 'silah', name: 'Silah' },
  { id: 'zirh', name: 'Zırh' },
  { id: 'kask', name: 'Kask' },
  { id: 'kalkan', name: 'Kalkan' },
  { id: 'kupe', name: 'Küpe' },
  { id: 'bilezik', name: 'Bilezik' },
  { id: 'kolye', name: 'Kolye' },
  { id: 'ayakkabi', name: 'Ayakkabı' },
  { id: 'tilsim', name: 'Tılsım' },
  { id: 'eldiven', name: 'Eldiven' }
];

// Real Valmeryn2 values sourced from Server SQL/player.sql (item_attr & item_attr_rare)
export const BONUSES = {
  normal: {
    silah: [
      ['Güç / Çeviklik / Zeka / Canlılık', '+2 / +4 / +6 / +8 / +12'],
      ['Yarı İnsanlara Karşı Güçlü', '%1 / %2 / %3 / %5 / %10'],
      ['Kritik / Delici Vuruş Şansı', '%1 / %2 / %3 / %5 / %10'],
      ['Büyü Hızı', '%2 / %4 / %6 / %10 / %20'],
      ['Zehirleme / Kanama / Sersemletme / Yavaşlatma', '%1 / %2 / %3 / %5 / %8'],
      ['Şeytan / Ölümsüz / Ork / Mistik / Hayvan', '%2 / %4 / %6 / %10 / %20']
    ],
    zirh: [
      ['Maksimum HP', '+500 / +1000 / +1500 / +2000'],
      ['Saldırı Değeri', '+5 / +10 / +15 / +30 / +50'],
      ['Kılıç / Çiftel / Bıçak / Çan / Yelpaze / Ok / Pençe Sav.', '%2 / %4 / %6 / %10 / %15'],
      ['Ateş / Şimşek / Rüzgar / Büyü Dayanıklılığı', '%2 / %4 / %6 / %10 / %15'],
      ['Hasar HP / SP Emilimi', '%1 / %2 / %3 / %5 / %10'],
      ['Yakın Dövüş Saldırı Yansıtma', '%2 / %4 / %6 / %10 / %15']
    ],
    kask: [
      ['Yarı İnsanlara Karşı Güçlü', '%1 / %2 / %3 / %5 / %10'],
      ['Büyü / Ateş / Şimşek / Rüzgar Dayanıklılığı', '%2 / %4 / %6 / %10 / %15'],
      ['Zehirleme / Kanama Şansı', '%1 / %2 / %3 / %5 / %8'],
      ['HP / SP Üretimi', '%4 / %8 / %12 / %20 / %30'],
      ['Saldırı Hızı', '%1 / %2 / %3 / %5 / %8'],
      ['Oklardan Korunma Şansı', '%2 / %4 / %6 / %10 / %15']
    ],
    kalkan: [
      ['Sersemlik Karşısında Bağışıklık', 'Aktif (1)'],
      ['Yavaşlatma Karşısında Bağışıklık', 'Aktif (1)'],
      ['Yarı İnsanlara Karşı Güçlü', '%1 / %2 / %3 / %5 / %10'],
      ['Güç / Çeviklik / Zeka / Canlılık', '+2 / +4 / +6 / +8 / +12'],
      ['Yakın Dövüş Saldırılarını Bloklama', '%2 / %4 / %6 / %10 / %15'],
      ['%20 EXP / Yang Düşürme Şansı', '%2 / %4 / %6 / %8 / %20']
    ],
    kupe: [
      ['Yarı İnsanlara Karşı Güçlü', '%1 / %2 / %3 / %5 / %10'],
      ['Kılıç / Çiftel / Bıçak / Çan / Yelpaze / Ok / Pençe Sav.', '%2 / %4 / %6 / %10 / %15'],
      ['Şeytan / Ölümsüz / Ork / Mistik / Hayvan', '%2 / %4 / %6 / %10 / %20'],
      ['Hareket Hızı', '%2 / %4 / %6 / %10 / %20'],
      ['Zehre Karşı Koyma', '%1 / %2 / %3 / %4 / %5'],
      ['İki Kat Eşya Düşürme Şansı', '%2 / %4 / %6 / %8 / %20']
    ],
    bilezik: [
      ['Maksimum HP', '+500 / +1000 / +1500 / +2000'],
      ['Yarı İnsanlara Karşı Güçlü', '%1 / %2 / %3 / %5 / %10'],
      ['Delici Vuruş Şansı', '%1 / %2 / %3 / %5 / %10'],
      ['Büyü / Ateş / Şimşek / Rüzgar Dayanıklılığı', '%2 / %4 / %6 / %10 / %15'],
      ['Hasar HP Emilimi', '%1 / %2 / %3 / %5 / %10'],
      ['Şeytan / Ölümsüz / Ork / Hayvan', '%2 / %4 / %6 / %10 / %20']
    ],
    kolye: [
      ['Maksimum HP', '+500 / +1000 / +1500 / +2000'],
      ['Kritik / Delici Vuruş Şansı', '%1 / %2 / %3 / %5 / %10'],
      ['Kılıç / Çiftel / Bıçak / Çan / Yelpaze / Ok / Pençe Sav.', '%2 / %4 / %6 / %10 / %15'],
      ['HP / SP Üretimi', '%4 / %8 / %12 / %20 / %30'],
      ['Sersemletme Şansı', '%1 / %2 / %3 / %5 / %8']
    ],
    ayakkabi: [
      ['Maksimum HP', '+500 / +1000 / +1500 / +2000'],
      ['Kritik Vuruş Şansı', '%1 / %2 / %3 / %5 / %10'],
      ['Kılıç / Çiftel / Bıçak / Çan / Yelpaze / Ok / Pençe Sav.', '%2 / %4 / %6 / %10 / %15'],
      ['Saldırı Hızı', '%1 / %2 / %3 / %5 / %8'],
      ['Oklardan Korunma Şansı', '%2 / %4 / %6 / %10 / %15']
    ],
    tilsim: [
      ['Buz / Karanlık / Toprak Direnci', '%10 / %15 / %20 / %25'],
      ['Zodyak / Böcek / Çöl Canavarlarına Karşı Güç', '%10 / %15 / %20 / %30'],
      ['Yarı İnsanlara Karşı Direnç', '%3 / %6 / %10'],
      ['Kılıç / Çiftel / Bıçak / Ok / Çan / Yelpaze Kopuş', '%2 / %3 / %4 / %5'],
      ['Savunma Oranı', '%2 / %3 / %4 / %5']
    ],
    eldiven: [
      ['Maksimum HP', '+500 / +1000 / +1500 / +2000'],
      ['Güç / Çeviklik / Zeka / Canlılık', '+2 / +4 / +6 / +8 / +12'],
      ['Kritik / Delici Vuruş Şansı', '%1 / %2 / %3 / %5 / %10'],
      ['Yarı İnsanlara Karşı Güçlü', '%1 / %2 / %3 / %5 / %10'],
      ['Patron / Büyü Hızı / Saldırı Hızı', '%1–%20']
    ]
  },
  rare: {
    silah: [
      ['Saldırı Değeri (6–7)', '+5 .. +50'],
      ['Büyülü Saldırı Değeri (6–7)', '+5 .. +50'],
      ['Element Gücü (Ateş/Buz/Şimşek/Rüzgar/Toprak/Karanlık)', '%1 .. %15'],
      ['Maksimum HP / SP (6–7)', '+50 .. +500 / +5 .. +80'],
      ['Yetenek Bekleme Süresi Azaltma (-%20 Şans)', '%1 .. %5']
    ],
    zirh: [
      ['%90 HP Üstünde Hasar Azaltma', '%1 .. %5'],
      ['Element & Büyü Direnci (Ateş/Buz/Şimşek/Rüzgar/Toprak/Karanlık)', '%1 .. %10'],
      ['Yarı İnsanlara Karşı Direnç', '%1 .. %10'],
      ['Yetenek Savunma / Saldırı Bonusu', '%1 .. %10'],
      ['Saldırı Değeri (6–7)', '+5 .. +50']
    ],
    kask: [
      ['Saldırı Değeri / Büyülü Saldırı', '+5 .. +50'],
      ['Maksimum HP', '+50 .. +500'],
      ['Zehirleme / Zehre Karşı Koyma', '%1 .. %5']
    ],
    kalkan: [
      ['Saldırı Değeri / Büyülü Saldırı', '+5 .. +50'],
      ['Maksimum HP', '+50 .. +500'],
      ['Dereceye Göre Hasar Bonusu', '%1 .. %5']
    ],
    kupe: [
      ['Saldırı Değeri / Büyülü Saldırı', '+5 .. +50'],
      ['Maksimum HP', '+50 .. +500'],
      ['SP Geri Kazanım Şansı', '%1 .. %3']
    ],
    bilezik: [
      ['Saldırı Değeri / Büyülü Saldırı', '+5 .. +50'],
      ['Maksimum HP', '+50 .. +500'],
      ['Zehirleme Değişimi', '%1 .. %5']
    ],
    kolye: [
      ['Saldırı Değeri / Büyülü Saldırı', '+5 .. +50'],
      ['Maksimum HP', '+50 .. +500'],
      ['Yetenek Süresi Uzatma', '+1 .. +10 sn']
    ],
    ayakkabi: [
      ['Saldırı Değeri / Büyülü Saldırı', '+5 .. +50'],
      ['Maksimum HP', '+50 .. +500'],
      ['Yetenek İtme / Sersemletme Direnci', '%1 .. %5']
    ],
    tilsim: [
      ['Element Gücü (Ateş/Buz/Şimşek/Rüzgar/Toprak/Karanlık)', '%1 .. %15'],
      ['Büyü Direnci (6–7)', '%1 .. %15']
    ],
    eldiven: [
      ['Saldırı Değeri / Büyülü Saldırı', '+5 .. +50'],
      ['Maksimum HP', '+50 .. +500']
    ]
  }
};

// shortcut: static sample ranking data; replace with /api/rankings fetch when backend endpoint is wired.
export const PLAYERS = [
  { rank: 1, name: 'KralArthur', cls: 'Savaşçı', empire: 'Jinno', level: 120, champ: 30, guild: 'VALHALLA', hours: 412 },
  { rank: 2, name: 'GölgeHan', cls: 'Ninja', empire: 'Shinsoo', level: 120, champ: 28, guild: 'OSMANLI', hours: 389 },
  { rank: 3, name: 'BüyücüZeref', cls: 'Sura', empire: 'Jinno', level: 120, champ: 25, guild: 'VALHALLA', hours: 365 },
  { rank: 4, name: 'AyIşığı', cls: 'Şaman', empire: 'Chunjo', level: 120, champ: 22, guild: 'ANATOLIA', hours: 340 },
  { rank: 5, name: 'KurtPençesi', cls: 'Lycan', empire: 'Shinsoo', level: 120, champ: 19, guild: 'OSMANLI', hours: 318 },
  { rank: 6, name: 'DemirYumruk', cls: 'Savaşçı', empire: 'Chunjo', level: 118, champ: 12, guild: 'ANATOLIA', hours: 285 },
  { rank: 7, name: 'KızılOk', cls: 'Ninja', empire: 'Jinno', level: 115, champ: 5, guild: 'EFSANE', hours: 244 },
  { rank: 8, name: 'KaraAlev', cls: 'Sura', empire: 'Shinsoo', level: 112, champ: 0, guild: 'KIZILELMA', hours: 210 }
];

export const GUILDS = [
  { rank: 1, name: 'VALHALLA', leader: 'KralArthur', empire: 'Jinno', level: 20, wins: 48, points: 18450 },
  { rank: 2, name: 'OSMANLI', leader: 'GölgeHan', empire: 'Shinsoo', level: 20, wins: 44, points: 17210 },
  { rank: 3, name: 'ANATOLIA', leader: 'AyIşığı', empire: 'Chunjo', level: 20, wins: 39, points: 15890 },
  { rank: 4, name: 'EFSANE', leader: 'KızılOk', empire: 'Jinno', level: 19, wins: 31, points: 13420 },
  { rank: 5, name: 'KIZILELMA', leader: 'KaraAlev', empire: 'Shinsoo', level: 18, wins: 27, points: 11980 }
];

export const SYSTEMS = [
  { title: 'Efsun Botu (F5)', desc: 'K Envanteri destekli hızlı ve akıllı efsun botu ile beklemeden ideal bonusları yakalayın.' },
  { title: 'Auto Sell v2 (F7 / F10)', desc: 'Ctrl+Z+Sağ Tık ile ekleme ve 3+ efsun koruma kalkanı ile güvenli otomatik satış.' },
  { title: 'Sandık Aynası', desc: 'Alt+Sağ Tık ile sandık içeriklerini önizleyin; 3 açımlık Gacha sandık desteğiyle.' },
  { title: 'Mob Drop Info v2', desc: 'Canavarların element güçlerini, dirençlerini ve düşebilecek eşya oranlarını tek pencerede görün.' },
  { title: 'Mitsi Simya & 7. Slot', desc: 'Görev gerektirmeden açık Ejderha Ametisti slotu, set bonusu ve simya efsun değişimi.' },
  { title: 'K Envanteri & Çevrimdışı Pazar', desc: 'Beceri kitapları, taşlar ve yükseltme eşyaları için özel K Envanteri ve Won/Gaya pazar ekonomisi.' }
];

export const TALISMANS = [
  { id: 'ates', name: 'Ateş Tılsımı', element: 'Ateş', color: '#f97316' },
  { id: 'buz', name: 'Buz Tılsımı', element: 'Buz', color: '#38bdf8' },
  { id: 'toprak', name: 'Toprak Tılsımı', element: 'Toprak', color: '#a3e635' },
  { id: 'karanlik', name: 'Karanlık Tılsımı', element: 'Karanlık', color: '#c084fc' },
  { id: 'ruzgar', name: 'Rüzgar Tılsımı', element: 'Rüzgar', color: '#2dd4bf' },
  { id: 'simsek', name: 'Şimşek Tılsımı', element: 'Şimşek', color: '#facc15' }
];

export const DUNGEONS = [
  { name: 'Şeytan Kulesi', boss: 'Lusifer', level: 'Sv. 40+', element: 'Karanlık' },
  { name: 'Örümcek Barones Yuvası', boss: 'Örümcek Barones', level: 'Sv. 50+', element: 'Toprak' },
  { name: 'Mavi Ejderha Odası', boss: 'Beran-Setaou', level: 'Sv. 75+', element: 'Şimşek' },
  { name: 'Şeytan Katakombu', boss: 'Azrail', level: 'Sv. 75+', element: 'Karanlık' },
  { name: 'Kırmızı Ejderha Kalesi', boss: 'Razadör', level: 'Sv. 100+', element: 'Ateş' },
  { name: 'Nemere Gözlemevi', boss: 'Nemere', level: 'Sv. 100+', element: 'Buz' },
  { name: 'Meley İni (Lonca)', boss: 'Ejderha Kraliçesi Meley', level: 'Sv. 105+', element: 'Ateş' },
  { name: 'Zodyak Tapınağı', boss: '12 Zodyak Muhafızı', level: 'Sv. 90+', element: 'Tüm Elementler' },
  { name: 'Gemi Savunması (Hidra)', boss: 'Hidra', level: 'Sv. 105+', element: 'Buz' }
];

export const FAQS = [
  {
    q: 'Valmeryn2 nasıl bir sunucu yapısına sahip?',
    a: '1–120 seviye aralığında, Yohara (Şampiyon seviyesi), Mitsi Simya (7. Slot Ametist dahil) ve 6./7. efsunların aktif olduğu uzun ömürlü bir Official Emek sunucusudur.'
  },
  {
    q: 'Efsun Botu ve Auto Sell ücretsiz mi?',
    a: 'Evet. F5 Efsun Botu, F7 Auto Sell v2 (3+ efsun korumalı), K Envanteri ve Sandık Aynası tüm oyunculara başlangıçtan itibaren ücretsiz olarak sunulur.'
  },
  {
    q: 'Lonca savaşları ve sıralama nasıl işler?',
    a: 'Lonca savaşları kazanma sayısı ve puan sistemine göre anlık takip edilir. En yüksek puana sahip loncalar haftalık ve sezonluk ödüller kazanır.'
  },
  {
    q: 'Hangi diller destekleniyor?',
    a: 'Türkçe başta olmak üzere İngilizce, Almanca, Fransızca, İspanyolca dahil toplam 12 dil oyun içi ayarlardan anlık değiştirilebilir.'
  }
];
