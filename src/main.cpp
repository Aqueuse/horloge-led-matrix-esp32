#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>

MatrixPanel_I2S_DMA *dma_display = nullptr;

void setup() {
    // Configuration par défaut des PINs pour l'ESP32
    HUB75_I2S_CFG mxconfig(32, 32, 1);

    // Note : Si ton câblage physique de la nappe grise utilise des PINs spécifiques,
    // c'est ici qu'on viendra les mapper (ex: mxconfig.gpio.e = 18; etc.)

    // Allocation et démarrage du contrôleur DMA
    dma_display = new MatrixPanel_I2S_DMA(mxconfig);
    dma_display->begin();

    // On règle la luminosité assez basse (0 à 255) pour ne pas s'exploser les yeux
    dma_display->setBrightness8(50);

    // On nettoie l'écran pour partir sur une base noire
    dma_display->clearScreen();
}

void loop() {
    // Création de la couleur Rouge au format 16-bit (RGB565) utilisé par la lib
    uint16_t rouge = MatrixPanel_I2S_DMA::color565(255, 0, 0);

    // Allumage de la toute première LED en haut à gauche
    dma_display->drawPixel(0, 0, rouge);

    // On laisse allumé un petit moment
    delay(1000);
}