
TARGET := tuyad

SRC_FILES:=$(wildcard *.c)
OBJ_FILES:=$(SRC_FILES:.c=.o)
CFLAGS += -I. -Wall -Wextra
# LD_LIBS:= -lubus -lubox -ljson-c -llink_core -lmiddleware_implementation -lplatform_port -lutils_modules -luci

# dev
LD_LIBS:= -lubus -lubox -ljson-c -llink_core -lmiddleware_implementation -lplatform_port -lutils_modules -luci



.PHONY : all clean

all : $(TARGET)

$(TARGET) : $(OBJ_FILES)
	$(CC) $(CFLAGS) $^ $(LD_LIBS) -o $@

$(OBJ_FILES) : %.o : %.c 
	$(CC) $(CFLAGS) -c $< -o $(@)

clean : 
	rm -f $(TARGET) $(OBJ_FILES)
# 	OBJ is dev
