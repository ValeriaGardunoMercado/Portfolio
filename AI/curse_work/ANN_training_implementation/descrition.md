# ANN Training & Implementation: Voltaje → Distancia

Práctica de **entrenamiento e implementación de una red neuronal artificial (ANN)** para linealizar un sensor de distancia. La red se entrena en Python (scikit-learn) para convertir el **voltaje de salida del sensor** en **distancia (cm)**, y después se implementa la inferencia (*feedforward*) directamente en un **Arduino** usando los pesos, sesgos y escaladores obtenidos del entrenamiento.

## Contexto

La relación entre el voltaje que entrega el sensor y la distancia medida **no es lineal**: a voltajes bajos un pequeño cambio representa una gran diferencia de distancia, y a voltajes altos la curva se aplana. Una red neuronal pequeña puede aprender esa curva a partir de mediciones reales, sin necesidad de conocer la ecuación del sensor.

El flujo completo de la práctica es:

```
Voltaje (V) → escalado → red neuronal → des-escalado → Distancia (cm)
```

## Estructura del repositorio

```
ANN_training_implementation/
├── ANN.ipynb                      # Entrenamiento, validación y exportación de parámetros
├── datos.csv                      # Mediciones reales (voltaje, distancia)
├── Implementacion/
│   └── Implementacion.ino         # Inferencia de la red en Arduino
└── README.md
```

## Datos

`datos.csv` contiene las mediciones del sensor con dos columnas:

| Columna     | Descripción                          | Unidad |
|-------------|--------------------------------------|--------|
| `voltaje`   | Voltaje de salida del sensor (entrada de la red) | V |
| `distancia` | Distancia real medida (salida de la red)         | cm |

## Modelo

| Parámetro               | Valor                         |
|-------------------------|-------------------------------|
| Tipo                    | `MLPRegressor` (scikit-learn) |
| Capas ocultas           | `(8, 8)`                      |
| Activación              | ReLU (capas ocultas), lineal en la salida |
| Optimizador             | `lbfgs`                       |
| Iteraciones máximas     | 1000                          |
| Entrada / Salida        | 1 neurona (voltaje) / 1 neurona (distancia) |

### Escalado de datos

La entrada y la salida se estandarizan con `StandardScaler`:

```
z = (x − media) / desviación
```

- Se usan **dos escaladores**: `scalerX` para el voltaje y `scalerY` para la distancia.
- La red predice en escala z, por lo que la salida se convierte de vuelta a cm con:

```
cm = salida · scale_Y + mean_Y
```

## Cómo ejecutar

### 1. Requisitos

```bash
pip install numpy pandas matplotlib scikit-learn jupyter
```

### 2. Entrenar la red

Abre `ANN.ipynb` y ejecuta las celdas en orden. El notebook:

1. Carga `datos.csv`.
2. Escala entrada y salida.
3. Entrena la red.
4. Calcula el error (MSE / RMSE) y grafica la curva de la red contra los datos reales.
5. Imprime los **parámetros del modelo** (`mean_`, `scale_`, pesos `W` y sesgos `b`).
6. Verifica que la **predicción manual con matrices** coincide con la de scikit-learn.

### 3. Implementar en Arduino

1. Copia los valores impresos en el notebook (escaladores, pesos y sesgos) a `Implementacion/Implementacion.ino`.
2. Sube el sketch a la placa.
3. Abre el **Monitor Serial** y compara las predicciones con las del notebook.

> ⚠️ Cada vez que se reentrena la red los parámetros cambian. Asegúrate de copiar **siempre los valores de la última versión entrenada**.

## Inferencia manual (feedforward)

La red se reduce a multiplicaciones de matrices, que son las que se replican en C:

```
a = (v − mean_X) / scale_X                 # escalar la entrada
a = ReLU(a · W1 + b1)                      # capa oculta 1
a = ReLU(a · W2 + b2)                      # capa oculta 2
y = a · W3 + b3                            # capa de salida (sin ReLU)
distancia_cm = y · scale_Y + mean_Y        # des-escalar
```

## Prueba de validación

Para comprobar que la implementación en Arduino coincide con Python, se evalúan los mismos voltajes en ambos:

| Voltaje (V) | Python (cm) | Arduino (cm) |
|:-----------:|:-----------:|:------------:|
| 2.50        |             |              |
| 1.50        |             |              |
| 1.00        |             |              |
| 0.50        |             |              |

*(Completar con los valores obtenidos. Pueden existir diferencias mínimas por usar `float` de 32 bits en Arduino frente a `double` en Python.)*

## Resultados

- **MSE:** _completar_ cm²
- **RMSE:** _completar_ cm

## Notas

- Con pocos datos, el error medido sobre los mismos datos de entrenamiento es optimista. Si se desea una estimación más realista, se puede usar validación cruzada.
- La red usa ReLU, por lo que la curva resultante está formada por tramos rectos; esto es normal.
- Fuera del rango de voltajes medido, la predicción de la red no es confiable.

