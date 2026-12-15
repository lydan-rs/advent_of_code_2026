OBJECTS = main.o stb_ds.o range.o instruction.o

day11: $(OBJECTS) 
	gcc -lm $^ -o $@

main.o: main.c stb_ds.h
	gcc -c $< -o $@


stb_ds.o: stb_ds.c stb_ds.h
	gcc -c $< -o $@

range.o: range.c range.h
	gcc -c $< -o $@

instruction.o: instruction.c instruction.h
	gcc -c $< -o $@

.PHONY: clean
clean:
	rm day11 $(OBJECTS)

.PHONY: run
run:
	./day11
