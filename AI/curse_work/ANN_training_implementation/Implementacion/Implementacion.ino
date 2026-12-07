const int pinPot = 36;

// Parametros del StandardScaler (X: voltaje, Y: distancia)
const float mu_x = 0.95984416;
const float sigma_x = 0.65297075;
const float mu_y = 42.13636364;
const float sigma_y = 22.00835679;

// Pesos y bias entrenados en Python
const float W1[1][8] = {
  {-0.70422451, -0.64706726, 0.73340891, 0.50788531, 0.89858562, 1.1238757, -0.10167593, 0.19172359}
};
const float b1[8] = {
  0.87702096, -0.73610013, 1.02120258, 0.64509571, -0.3177281, 1.04866742, -0.70049518, -0.88503018
};

const float W2[8][8] = {
  {-0.58743252, 0.46559943, 0.33985637, 0.34334149, 0.68828475, 0.68520631, -0.15871757, 0.31951596},
  {-0.46639841, -0.34857785, -0.43575666, 0.37297213, 0.338644, -0.10426741, -0.03280832, 0.33506311},
  {-0.05993913, -0.6745428, -0.58795032, -0.05971565, 0.4809325, 0.00645959, 0.82739098, 0.21820836},
  {-0.1749068, -0.4766874, 0.24146896, -0.61529073, 0.3970883, 0.10974137, -0.19877116, -0.453263},
  {-0.2269627, 0.14519658, 0.08576754, 0.04638684, 0.26914025, -0.48601878, -0.64171298, -0.41381745},
  {0.17942204, -1.30231163, -0.04116204, -0.5982719, 0.08845395, -0.67040568, 0.65893471, -0.44255327},
  {-0.37072053, -0.16039369, 0.39219466, -0.49226811, 0.4129065, -0.49349343, 0.5821458, -0.03830246},
  {0.57998867, -0.49424495, 0.29233607, -0.75862278, 0.08838669, -0.46404992, 0.05773385, -0.46584457}
};
const float b2[8] = {
  -0.22643423, 0.17912526, -0.53380812, 0.28426977, -0.18075316, -0.08858082, 0.21087788, -0.5143632
};

const float W3[8][1] = {
  {0.12228822},
  {1.17368797},
  {-0.29556714},
  {0.65819211},
  {0.36932694},
  {0.65097424},
  {-0.73284834},
  {-0.51564965}
};
const float b3[1] = {-0.00156277};

float relu(float x) {
  if (x >= 0) {
    return x;
  } else {
    return 0;
  }
}

float feedforward(float vin) {
  float h1[8];
  float h2[8];
  float x_esc = (vin - mu_x) / sigma_x;

  // Capa oculta 1
  for (int j = 0; j < 8; j++) {
    float suma = b1[j] + x_esc * W1[0][j];
    h1[j] = relu(suma);
  }

  // Capa oculta 2
  for (int j = 0; j < 8; j++) {
    float suma = b2[j];
    for (int i = 0; i < 8; i++) {
      suma += h1[i] * W2[i][j];
    }
    h2[j] = relu(suma);
  }

  // Capa de salida
  float y_esc = b3[0];
  for (int i = 0; i < 8; i++) {
    y_esc += h2[i] * W3[i][0];
  }

  // Regresar a centimetros
  return y_esc * sigma_y + mu_y;
}

void setup() {
  Serial.begin(115200);
  pinMode(pinPot, INPUT);
  delay(500);

  // Prueba con valores fijos para comparar contra Python
  float v_prueba[] = {2.50, 1.50, 1.00, 0.50};
  Serial.println("Prueba feedforward:");
  for (int i = 0; i < 4; i++) {
    Serial.print("V: ");
    Serial.print(v_prueba[i]);
    Serial.print(" -> d: ");
    Serial.print(feedforward(v_prueba[i]));
    Serial.println(" cm");
  }
  Serial.println();
}

void loop() {
  int lectura = analogRead(pinPot);
  float voltaje = lectura * (3.3 / 4095.0);
  float distancia = feedforward(voltaje);

  Serial.print("Voltaje: ");
  Serial.print(voltaje, 3);
  Serial.print(" V\tDistancia: ");
  Serial.print(distancia, 2);
  Serial.println(" cm");

  delay(250);
}