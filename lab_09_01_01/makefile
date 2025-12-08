OBJS := out/struct.o out/main.o

C_FILES := src/struct.c /src/main.c

FLAGS := -std=gnu99 -Iinc -Wall -Werror -Wpedantic -Wextra

app.exe : $(OBJS)
	gcc $(OBJS) -o app.exe

out/%.o : */%.c inc/*.h
	mkdir -p out
	$(CC) $(FLAGS) -g -c $< -o $@

.PHONY: clean
clean :
	rm -f out/* ./*.exe

app_msan.exe : $(C_FILES)
	clang -o app.exe $(FLAGS) -fsanitize=memory -fPIE -pie -fno-omit-frame-pointer -g $(C_FILES) -lm

app_ubsan.exe : $(C_FILES)
	clang -o app.exe $(FLAGS) -fsanitize=undefined -fno-omit-frame-pointer -g $(C_FILES) -lm

app_asan.exe : $(C_FILES)
	clang -o app.exe $(FLAGS) -fsanitize=address -fno-omit-frame-pointer -g $(C_FILES) -lm

unit_tests.exe : out/struct.o out/check_main.o out/check_bin_search.o
	gcc -o $@ $(FLAGS) $^ -lcheck -lm

.PHONY: unit
unit: unit_tests.exe
	./unit_tests.exe

.PHONY: func
func: app.exe
	./func_tests/scripts/func_tests.sh

.PHONY: unit_home
unit_home: out/struct.o out/check_main.o out/check_bin_search.o
	gcc -o unit_tests.exe -g $(FLAGS) $^ -lcheck -lm -lpthread -lrt -lsubunit