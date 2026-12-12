day9: main.o stb_ds.o
	gcc -lm $^ -o $@

main.o: main.c stb_ds.h
	gcc -c $< -o $@


stb_ds.o: stb_ds.c stb_ds.h
	gcc -c $< -o $@


.PHONY: clean
clean:
	rm day9 main.o stb_ds.o

.PHONY: run
run:
	./day9
