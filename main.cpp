// --- Pines de Relés Optoacoplados (Lógica inversa: LOW = ON) ---
const int RELE_PELTIER_NFT = 16; // Celda Peltier 1 (Sistema NFT)
const int RELE_PELTIER_DWC = 17; // Celda Peltier 2 (Raíz Flotante)
const int RELE_BOMBA_O2    = 18; // Bomba de Oxígeno / Aireador DWC

void controlarClimaYOxigeno(float tempNFT, float tempDWC) {
  // 1. Sincronización térmica independiente por tanque (Objetivo < 22°C)
  digitalWrite(RELE_PELTIER_NFT, (tempNFT > 22.0) ? LOW : HIGH);
  digitalWrite(RELE_PELTIER_DWC, (tempDWC > 22.0) ? LOW : HIGH);

  // 2. Control de Oxigenación en Raíz Flotante (DWC)
  // Si el agua está tibia (> 21.5°C), fuerza oxigenación continua
  if (tempDWC > 21.5) {
    digitalWrite(RELE_BOMBA_O2, LOW); // Aireador encendido continuo
  } else {
    // Ciclo de ahorro energético: 15 min ON / 15 min OFF
    bool cicloActivo = (millis() / 900000) % 2 == 0;
    digitalWrite(RELE_BOMBA_O2, cicloActivo ? LOW : HIGH);
  }
}