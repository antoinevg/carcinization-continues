
CC		= gcc
CFLAGS	= -I. -g -fdata-sections -ffunction-sections -DHACKRF_ONE
LDFLAGS = -Wl,--gc-sections
#LDFLAGS = -dead_strip # Clang

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

clean:
	rm -rf *.o


HEADERS = board.h trait_max283x.h impl_max2831.h impl_max2837.h impl_max2839.h
OBJS	= board.o rf_path.o impl_max2831.o impl_max2837.o impl_max2839.o

trait: $(HEADERS) $(OBJS)
	$(CC) $(CFLAGS) -o trait $(OBJS) $(LDFLAGS)

symbols:
	nm -l --defined-only ./trait | grep '/trait'
