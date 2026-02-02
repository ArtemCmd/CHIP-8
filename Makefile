CC = wcc
CL = wlink

CCFLAGS = -0 -bc -bt=dos -ms -zastd=c99 -zld -i=include -s -oabchitrml
LFLAGS  = SYS DOS OPT st=8192

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

SEP = \

OBJS = $(OBJ_DIR)$(SEP)chip8.obj $(OBJ_DIR)$(SEP)graphics.obj $(OBJ_DIR)$(SEP)keyboard.obj $(OBJ_DIR)$(SEP)sound.obj $(OBJ_DIR)$(SEP)main.obj
TARGET = $(BIN_DIR)$(SEP)CHIP8.exe

all: chip8.exe

chip8.exe: .SYMBOLIC bin obj clean $(OBJS)
    $(CL) NAME $(BIN_DIR)$(SEP)CHIP8 $(LFLAGS) FILE {$(OBJS)}

clean: .SYMBOLIC
    @!if exist $(BIN_DIR)$(SEP)*.exe del /Q $(BIN_DIR)$(SEP)*.exe
    @!if exist $(OBJ_DIR)$(SEP)*.obj del /Q $(OBJ_DIR)$(SEP)*.obj

dosbox-x: .SYMBOLIC $(TARGET)
	$(DOSBOX)$(SEP)dosbox-x $(TARGET) -o "test.ch8" -fastlaunch

bin:
	mkdir $(BIN_DIR)

obj:
	mkdir $(OBJ_DIR)

{$(SRC_DIR)}.c{$(OBJ_DIR)}.obj:
    $(CC) $(CCFLAGS) -fo=$@ $<
