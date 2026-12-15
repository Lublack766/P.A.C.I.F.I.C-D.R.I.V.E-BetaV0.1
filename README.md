# D.R.I.V.E P.A.C.I.F.I.C — V0.22

Proyecto original de supervivencia y conducción para PlayStation 3, escrito para
PSL1GHT/PS3DEV. La primera entrega técnica será una escena de conducción con
cámara en primera persona, cielo, ciclo solar, vehículo, anomalías y control de
mando. Los recursos visuales y de audio serán originales.

## Compilación

Requiere un entorno PS3DEV/PSL1GHT con `PS3DEV`, `PSL1GHT` y `ppu-gcc`.

```sh
make
make pkg
```

El paquete resultante será `DRIVEPACIFIC.pkg`.

## Estado V0.12

Esta versión añade el bucle de simulación nativo, el modelo de vehículo con
daños, combustible y reparación, y el primer sistema de anomalías. La
renderización RSX, los recursos artísticos, el audio y la física avanzada se
integrarán por módulos para respetar memoria y rendimiento de PS3. V0.3 añade
lectura nativa de dos puertos de mando y control del vehículo con el primer
mando. V0.4 añade el estado del mundo para carretera, clima, cobertura de
nubes, posición solar y visibilidad lunar, listo para conectarse al renderer.
V0.5 añade la primera misión de expedición con objetivo, recompensa y estados
de éxito o fracaso. V0.6 añade cámara en primera persona con balanceo por
velocidad, dirección y anomalías, además de un modelo de datos de HUD.
V0.7 añade nodos de chatarra coleccionables y daño progresivo al vehículo
dentro de zonas anómalas.
V0.8 añade el puente de datos del frame para conectar cámara, cielo, luna,
clima, anomalías y HUD con el renderer RSX.
V0.9 incorpora inicialización RSX, framebuffer, depth buffer, limpieza de
superficie y presentación de frames en la salida de vídeo de PS3. V0.10 añade
un color de cielo dinámico basado en sol, ciclo día/noche y anomalías. V0.11
añade el estado de menú animado, créditos, aviso de beta y la política técnica
para un actualizador separado por Wi-Fi. V0.12 añade estados de actualización:
disponible, salida solicitada y listo para instalar únicamente cuando el juego
ya está cerrado.
V0.14 corrige el movimiento accidental del vehículo en título/garaje,
sincroniza la versión del actualizador y añade cierre limpio del RSX.
V0.16 añade tracción, deslizamiento de ruedas, suspensión, daño por pérdida
de control y parámetros de reflejo listos para materiales RSX. La salida intenta
1080p cuando está disponible y usa 720p como objetivo estable.
V0.18 corrige el enlazado mixto C/C++ del renderer RSX y añade las rutas de
librerías necesarias para generar el ELF/SELF del juego.
V0.19 añade flags de compilación Cell/PS3, includes explícitos del SDK y copia
del manifiesto de actualización dentro de los archivos del PKG.
librerías necesarias para generar el ELF/SELF del juego.
V0.20 incluye localmente el icono XMB y la plantilla SFO para evitar fallos
del empaquetado cuando el runner no los encuentra en PS3DEV.
V0.21 corrige las rutas del workflow para compilar desde la raíz real del
repositorio. V0.22 publica automáticamente el diagnóstico de `make pkg` en
una incidencia si el empaquetado falla.
