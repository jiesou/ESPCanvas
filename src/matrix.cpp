#include "matrix.h"
#include <Arduino.h>

// Keep pin definitions private to implementation (not in header).
#define R1 14
#define G1 12
#define B1 13

#define R2 25
#define G2 26
#define B2 27

#define CH_A 23
#define CH_B 19
#define CH_C 5
#define CH_D 17
#define CH_E 18 // ONLY needed by 1/32 scan panels

#define CLK 16
#define LAT 4
#define OE 15

MatrixPanel_I2S_DMA *matrix = nullptr;

void matrix_init()
{
  HUB75_I2S_CFG::i2s_pins _pins = {R1, G1, B1, R2, G2, B2, CH_A, CH_B, CH_C, CH_D, CH_E, LAT, OE, CLK};
  HUB75_I2S_CFG mxconfig(MATRIX_WIDTH, MATRIX_HEIGHT, 1);

  mxconfig.driver = HUB75_I2S_CFG::SHIFTREG;
  mxconfig.line_decoder = HUB75_I2S_CFG::TYPE138;
  mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_20M;
  mxconfig.clkphase = false;

  matrix = new MatrixPanel_I2S_DMA(mxconfig);
  matrix->begin();
  matrix->setBrightness8(50);

  pinMode(CH_E, OUTPUT);
  digitalWrite(CH_E, LOW); // let CH_E to low if not used
}
