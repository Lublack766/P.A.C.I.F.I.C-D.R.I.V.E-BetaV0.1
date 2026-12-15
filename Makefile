TARGET = DRIVEPACIFIC
OFILES = source/main.o source/game.o source/vehicle.o source/anomaly.o source/input.o source/state.o source/garage.o source/world.o source/mission.o source/camera.o source/hud.o source/salvage.o source/render.o source/rsxutil.o source/menu.o source/update.o

CFLAGS = $(MACHDEP) -mcpu=cell -I$(PS3DEV)/ppu/include -Iinclude $(LIBPSL1GHT_INC) -std=gnu99 -Wall -O2
CXXFLAGS = $(MACHDEP) -mcpu=cell -I$(PS3DEV)/ppu/include -Iinclude $(LIBPSL1GHT_INC) -Wall -O2
LD = $(CXX)
LIBPATHS = -L$(PS3DEV)/ppu/lib -L$(PSL1GHT)/ppu/lib
LDFLAGS = -lrsx -lgcm_sys -lio -lsysutil -lrt -llv2 -lm

BUILDDIR = build
PKGFILES = data
ICON0 = data/ICON0.PNG
SFOXML = data/sfo.xml
TITLE = D.R.I.V.E P.A.C.I.F.I.C V0.29
APPID = DPB000001

include $(PSL1GHT)/ppu_rules

pkg: $(TARGET).pkg

run:
	ps3load $(TARGET).self

clean:
	rm -rf $(TARGET)*.pkg $(TARGET)*.self $(BUILDDIR)
