# Trixie 🥚

[English](README.md) · **Italiano**

Un animaletto virtuale da scrivania che vive su un piccolo schermo rotondo touch. Funziona **completamente offline**: niente Wi-Fi, Bluetooth o account. Il microfono serve solo a misurare il volume, e nessun audio viene registrato o inviato.

![Le espressioni di Trixie](docs/preview.png)

## Cosa fa

- **Nasce da un uovo** dopo 5 tocchi e si presenta.
- **Fa le fusa** se lo accarezzi e **ride** con 4 tocchi rapidi.
- **Balla a tempo** quando sente musica ritmata, di solito entro 10-20 secondi.
- **Si spaventa** per i rumori forti e improvvisi, poi si incuriosisce.
- Se resta solo si annoia, sbadiglia e **si addormenta**. Non muore e non fa mai sentire in colpa.
- Giocandoci **sblocca** guance, un nuovo colore, occhi a stella e arcobaleno. I progressi restano anche da spento.

## Comandi

| Azione | Risultato |
|---|---|
| BOOT premuto per 1 s | Attiva / toglie il muto |
| BOOT premuto per 10 s | Torna uovo e azzera i progressi (comodo prima di regalarlo) |
| BOOT quando è spento | Si risveglia |

A batteria si spegne da solo dopo 10 minuti di sonno, o dopo 10 minuti come uovo non toccato.

## Hardware

Spotpear **ESP32-S3 con LCD rotondo da 1,28", versione touch** (N16R8: 16 MB di flash, 8 MB di PSRAM), con schermo GC9A01, touch CST816D e audio ES8311. I pin sono in [`include/pins.h`](include/pins.h). Nella [pagina del produttore](https://spotpear.com/wiki/ESP32-S3-N16R8-AI-DeepSeek-XiaoZhi-XiaGe-Qwen-DouBao-1.28-inch-Round-LCD-BOX-TouchScreen.html) trovi anche il firmware originale, se vuoi tornare indietro.

## Compilazione

Serve [PlatformIO](https://platformio.org/).

```sh
pio run -e pet
tools/merge.sh pet
```

Se lo script non trova `pio`, imposta `PIO=/percorso/di/pio`.

## Installazione

La scrittura **sostituisce il firmware originale e le sue impostazioni**. I file pronti sono nell'[ultima release](https://github.com/ilsalgo/trixie/releases/latest). Puoi usare [esptool-js](https://espressif.github.io/esptool-js/) con Chrome o Edge; alla fine spegni e riaccendi il dispositivo.

| File | Indirizzo | Uso |
|---|---|---|
| `pet-full.bin` | `0x0` | Prima installazione (azzera i progressi) |
| `pet-aggiornamento.bin` | `0x10000` | Aggiornamento, conserva i progressi |
| `selftest-full.bin` | `0x0` | Prova di schermo, touch, suono, microfono e batteria (azzera i progressi). Per compilarla usa `-e selftest` e `tools/merge.sh selftest` |

## Personalizzazione

- **Nome dell'animaletto:** `PET_NAME` in [`include/config.h`](include/config.h).
- **Saluto per nome:** crea `include/owner.h` con `#define PET_OWNER_NAME "Nome"`. Git ignora questo file. Usa solo lettere senza accenti.
- I messaggi a schermo sono in [`src/main.cpp`](src/main.cpp).

## Sviluppo

Il comportamento è in `lib/pet`, in C++ puro e senza dipendenze dall'hardware, quindi si può provare sul computer:

```sh
pio test -e native    # test
tools/preview.sh      # disegna tutte le espressioni in dist/anteprima.png
```

## Limiti noti

- Riconosce il ritmo, non la melodia: la musica lenta o poco ritmata può sfuggirgli, e un parlato molto cadenzato può farlo ballare.
- Lo spegnimento automatico è nuovo e non è ancora stato confermato sul dispositivo.
- Non ha un orologio: si addormenta quando resta solo, non di notte.

## Crediti

Grafica con [LovyanGFX](https://github.com/lovyan03/LovyanGFX). Pin e alimentazione da [xiaozhi-esp32](https://github.com/78/xiaozhi-esp32); configurazione audio basata sul driver [esp-bsp](https://github.com/espressif/esp-bsp) di Espressif. Scritto con [Claude Code](https://claude.com/claude-code).

## Licenza

[MIT](LICENSE) per il codice di questo progetto. Le librerie incluse nei file pronti mantengono le proprie licenze.
