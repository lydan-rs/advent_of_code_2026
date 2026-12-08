day6: main.o stb_ds.o
	gcc -lm $^ -o $@

main.o: main.c stb_ds.h
	gcc -c $< -o $@


stb_ds.o: stb_ds.c stb_ds.h
	gcc -c $< -o $@


.PHONY: clean
clean:
	rm day6 main.o stb_ds.o

.PHONY: run
run:
	cat day6_processed_input.txt | ./day6
