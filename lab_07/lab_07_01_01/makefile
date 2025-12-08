OBJS := out/process.o out/main.o

C_FILES := src/process.c /src/main.c

FLAGS := -std=c99 -Iinc -Wall -Werror -Wpedantic -Wextra

app.exe : $(OBJS)
	gcc $(OBJS) -o app.exe

out/process.o : inc/process.h src/process.c
	mkdir -p out
	gcc src/process.c $(FLAGS) -c -o out/process.o

out/main.o : inc/process.h src/main.c
	mkdir -p out
	gcc src/main.c $(FLAGS) -c -o out/main.o

out/check_main.o : unit_tests/check_main.c inc/process.h inc/unit_tests.h
	mkdir -p out
	gcc -std=c99 $(FLAGS) -c unit_tests/check_main.c -o out/check_main.o

out/check_get_new_arr_len.o : unit_tests/check_get_new_arr_len.c inc/process.h inc/unit_tests.h
	mkdir -p out
	gcc -std=c99 $(FLAGS) -c unit_tests/check_get_new_arr_len.c -o out/check_get_new_arr_len.o

out/check_key.o : unit_tests/check_key.c inc/process.h inc/unit_tests.h
	mkdir -p out
	gcc -std=c99 $(FLAGS) -c unit_tests/check_key.c -o out/check_key.o

out/check_mysort.o : unit_tests/check_mysort.c inc/process.h inc/unit_tests.h
	mkdir -p out
	gcc -std=c99 $(FLAGS) -c unit_tests/check_mysort.c -o out/check_mysort.o

.PHONY: clean
clean :
	rm -f out/* ./*.exe

app_msan.exe : $(C_FILES)
	clang -o app.exe $(FLAGS) -fsanitize=memory -fPIE -pie -fno-omit-frame-pointer -g $(C_FILES) -lm

app_ubsan.exe : $(C_FILES)
	clang -o app.exe $(FLAGS) -fsanitize=undefined -fno-omit-frame-pointer -g $(C_FILES) -lm

app_asan.exe : $(C_FILES)
	clang -o app.exe $(FLAGS) -fsanitize=address -fno-omit-frame-pointer -g $(C_FILES) -lm

unit_tests.exe : out/process.o out/check_main.o out/check_get_new_arr_len.o out/check_key.o out/check_mysort.o
	gcc -o $@ $(FLAGS) $^ -lcheck -lm

.PHONY: unit
unit: unit_tests.exe
	./unit_tests.exe

.PHONY: func
func: app.exe
	./func_tests/scripts/func_tests.sh