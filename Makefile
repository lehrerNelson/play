play: main.c minimp3.h minimp3_ex.h
	clang -O2 -o play main.c -framework AudioToolbox -framework CoreFoundation
