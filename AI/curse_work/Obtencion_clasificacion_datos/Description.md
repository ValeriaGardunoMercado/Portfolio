# Clasificación de estado del calentador en TCLab

Proyecto enfocado en adquirir datos térmicos del kit **TCLab**, construir características a partir de la temperatura y sus derivadas, y entrenar un modelo de **regresión logística** para clasificar si el calentador está encendido (`1`) o apagado (`0`).

## Estructura del repositorio

* **`Firmware.ino`**: Código para el microcontrolador del TCLab encargado de la comunicación serial, lectura de sensores de temperatura y control de potencia del calentador.
* **`Obtencion_datos.ipynb`**: Notebook para enviar perfiles de encendido/apagado al calentador, registrar lecturas de tiempo y temperatura, y guardar el dataset experimental.
* **`data-classification.csv`**: Archivo CSV con las muestras recolectadas (`Time`, señal de control del calentador y temperatura medida).
* **`Entrenamiento.ipynb`**: Pipeline de procesamiento y modelado:
  * Definición de la variable objetivo binaria (`0` apagado, `1` encendido).
  * Suavizado de temperatura y cálculo numérico de primera ($\frac{dT}{dt}$) y segunda ($\frac{d^2T}{dt^2}$) derivada para reducir el efecto del ruido.
  * División en entrenamiento y prueba, escalado de características y entrenamiento con `LogisticRegression`.
  * Evaluación del error de clasificación, matriz de confusión y gráficas comparativas.

## Flujo de trabajo

1. Cargar el firmware en el hardware (`Firmware.ino`).
2. Ejecutar experimentos y exportar los datos (`Obtencion_datos.ipynb` $\rightarrow$ `data-classification.csv`).
3. Procesar señales, entrenar el modelo y evaluar resultados (`Entrenamiento.ipynb`).
