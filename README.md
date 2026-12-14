# D.R.I.V.E P.A.C.I.F.I.C — PS3 native project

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

## Estado

Esta carpeta contiene la base nativa y el primer bucle de aplicación. La
renderización RSX, los recursos artísticos, el audio y la física se integrarán
por módulos para respetar memoria y rendimiento de PS3.
