# Predicción de Precios de Autos Usados — VW y Audi

Este proyecto contiene un modelo de *Machine Learning* entrenado para estimar el precio de autos usados dentro del mercado de **Volkswagen (VW)** y **Audi** a partir de datos históricos y características del vehículo.

## Estructura del repositorio

* `model_data.ipynb`: *Notebook* con la exploración de datos, preprocesamiento, entrenamiento y evaluación del modelo.
* `audi.csv`: Conjunto de datos correspondiente a vehículos Audi.
* `vw.csv`: Conjunto de datos correspondiente a vehículos Volkswagen.

## Flujo de trabajo

1. **Preparación de datos:** Limpieza, tratamiento de valores faltantes o atípicos y selección de variables relevantes para la estimación del precio.
2. **Entrenamiento y evaluación:** Ajuste de modelos de regresión y validación del rendimiento predictivo sobre los datos de VW y Audi.
3. **Inferencia:** Generación de estimaciones de precio para nuevos registros con las mismas variables de entrada.

## Requisitos y ejecución

Abre `model_data.ipynb` en Jupyter Notebook o VS Code con un entorno de Python que incluya librerías científicas y de *Machine Learning* habituales (como `pandas`, `numpy`, `scikit-learn` y `matplotlib`), y ejecuta las celdas en orden.

## Nota

Las estimaciones generadas por el modelo dependen de la calidad, cobertura y vigencia de los datos utilizados en el entrenamiento, por lo que sirven como referencia analítica y no como tasación oficial.