TARGET = DRIVEPACIFIC
OFILES = source/main.o source/game.o source/vehicle.o source/anomaly.o source/input.o source/state.o source/garage.o source/world.o source/mission.o source/camera.o source/hud.o source/salvage.o source/render.o

CFLAGS = -I$(PS3DEV)/ppu/include -std=gnu99 -Wall -O2
LDFLAGS =

BUILDDIR = build
PKGFILES = data
TITLE = D.R.I.V.E P.A.C.I.F.I.C V0.8
APPID = DPB000001

include $(PSL1GHT)/ppu_rules

pkg: $(TARGET).pkg

run:
	ps3load $(TARGET).self

clean:
	rm -rf $(TARGET)*.pkg $(TARGET)*.self $(BUILDDIR)
