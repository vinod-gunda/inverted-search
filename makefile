obj := $(patsubst %.c, %.o,$(wildcard *.c))
a.out : $(obj)
	gcc $(obj) 

clean :
	rm *.o a.out