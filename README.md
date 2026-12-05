# BioSinfonía

BioSinfonía recibe las señales del Arduino Mega 2560 por USB y las convierte en sonido en tiempo real.

## Preparar Arduino

1. Conecta el Arduino Mega 2560 por USB y abre el sketch `sketch_nov13c_copy_20261127165237/sketch_nov13c_copy_20261127165237.ino` en Arduino IDE.
2. Si el Arduino ya está ejecutando el sketch de esta carpeta, pasa al siguiente paso. Si necesitas cargarlo, selecciona **Arduino Mega or Mega 2560** y el puerto correspondiente en **Herramientas**.
3. Cierra el **Monitor serie** y el **Serial Plotter** antes de abrir la página. Solo una aplicación puede usar el puerto a la vez.

El sketch está configurado a 115200 baudios y 250 muestras por segundo. Envía ECG (`ECG_PQRST`), EMG crudo (`EMG_RAW`) y envolvente EMG (`EMG_ENV`) en cada línea.

## Usar la página

1. Abre `BioSinfonia_BIOREM_UAN.html` con Chrome o Edge actualizado. Si el navegador bloquea el acceso al puerto desde un archivo local, sirve la carpeta mediante un servidor local y abre la dirección `http://localhost` que indique ese servidor.
2. En la barra superior, pulsa **Conectar Arduino**, elige el puerto COM del Mega en el selector del navegador y autoriza el acceso.
3. Al conectar, se abre **Ensamble clínico** con **ECG y EMG** en el mismo monitor y sobre el mismo eje de tiempo. El selector **EMG RAW / EMG ENV** cambia el trazado muscular. Usa **Solista** si quieres ampliar una sola señal o **Estudio** para ver ambas pistas en la consola.
4. Pulsa **Iniciar sonido** o **Reproducir** en Estudio. El ECG marca el ritmo y la actividad muscular modula los sonidos existentes de **Orquesta** o **Naturaleza**.
5. Para parar el sonido, pulsa **Detener sonido**. Para liberar el puerto, pulsa **Desconectar Arduino** antes de cerrar la página o desconecta el USB.

## Si algo falla

- Si el puerto no aparece o está ocupado, revisa el cable USB y el puerto seleccionado en Arduino IDE. Cierra el Monitor serie y el Serial Plotter antes de intentar de nuevo.
- Si la conexión se interrumpe, reconecta el Arduino y vuelve a seleccionarlo desde **Conectar Arduino**.
- Si no se oye nada, pulsa **Iniciar sonido** después de conectar y revisa el volumen del equipo y del navegador.
- Si el navegador bloquea el acceso al puerto, usa Chrome/Edge y abre la página desde `http://localhost`.
