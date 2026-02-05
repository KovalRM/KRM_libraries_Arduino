#include <KRM.h>

void setup() {
  Serial.begin(115200);
  while (!Serial) {}   // для плат з USB

  Serial.println("=== KRM map functions demo ===");

  // ===============================
  // 1. Fmap — float map (БЕЗ clamp)
  // ===============================
  float x1 = 1.5;
  float f1 = Fmap(x1, 0.0, 3.0, 0.0, 100.0);

  Serial.println("\nFmap (no clamp):");
  Serial.print("x = "); Serial.print(x1);
  Serial.print(" -> "); Serial.println(f1);   // ~50

  // поза діапазоном
  float x1_out = 5.0;
  float f1_out = Fmap(x1_out, 0.0, 3.0, 0.0, 100.0);

  Serial.print("x = "); Serial.print(x1_out);
  Serial.print(" -> "); Serial.println(f1_out); // >100 (немає обмеження)

  // =====================================
  // 2. Smap — safe map (int + clamp)
  // =====================================
  long x2 = 150;
  long s2 = Smap(x2, 0, 100, 0, 255);

  Serial.println("\nSmap (int + clamp):");
  Serial.print("x = "); Serial.print(x2);
  Serial.print(" -> "); Serial.println(s2);   // 255 (обмежено)

  long x2_neg = -50;
  long s2_neg = Smap(x2_neg, 0, 100, 0, 255);

  Serial.print("x = "); Serial.print(x2_neg);
  Serial.print(" -> "); Serial.println(s2_neg); // 0

  // =====================================
  // 3. SFmap — float map + clamp
  // =====================================
  float x3 = 4.2;
  float sf3 = SFmap(x3, 0.0, 3.0, 0.0, 100.0);

  Serial.println("\nSFmap (float + clamp):");
  Serial.print("x = "); Serial.print(x3);
  Serial.print(" -> "); Serial.println(sf3);  // 100 (обмежено)

  float x3_neg = -1.0;
  float sf3_neg = SFmap(x3_neg, 0.0, 3.0, 0.0, 100.0);

  Serial.print("x = "); Serial.print(x3_neg);
  Serial.print(" -> "); Serial.println(sf3_neg); // 0

  Serial.println("\n=== Demo finished ===");
}

void loop() {
  // тут нічого не потрібно
}
