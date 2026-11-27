
TARGET := tuyad

SRC_FILES:=$(wildcard *.c)
OBJ_FILES:=$(SRC_FILES:.c=.o)
CFLAGS += -I.
LD_LIBS:= -lubus -lubox -llink_core -lmiddleware_implemetation -lplatform_port -lutils_modules
# -lcjson
# -ltuya-iot-core-sdk

.PHONY : all clean

all : $(TARGET)

$(TARGET) : $(OBJ_FILES)
	$(CC) $(CFLAGS) $^ $(LD_LIBS) -o $@

$(OBJ_FILES) : %.o : %.c 
	$(CC) $(CFLAGS) -c $< -o $(@)

clean : 
	rm -f $(TARGET)
