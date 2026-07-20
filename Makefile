
APP=lab1edkN3251
OBJS=lab1edkN3251.o my_func.o

CC=gcc
CFLAGS=-Wall -Wextra -Werror

.PHONY: all clean analyze optim test

all: $(APP)

clean:
	rm -rf *.o $(APP)

my_func.o: my_func.c
	$(CC) $(CFLAGS) -c $<
	
$(APP).o : $(APP).c
	$(CC) $(CFLAGS) -c $<
	
$(APP): $(OBJS)
	$(CC) -o $@ $^
	
analyze:
	$(MAKE) clean
	$(MAKE) all CFLAGS="-Wall -Wextra -Werror -fanalyzer -g -O0"

optim:
	$(MAKE) clean
	$(MAKE) all CFLAGS="-Wall -Wextra -Werror -O3"

test: $(APP)
	@echo "\n------ ТЕСТ 1 ------"
	./$(APP) ./test/test1 пароль
	
	@echo "\n------ ТЕСТ 2 ------"
	@chmod 000 ./test/test2/noaccess
	@chmod 000 ./test/test2/public/not_so_public/very_secret.txt
	./$(APP) ./test/test2 secret
	
	@echo "\n------ ТЕСТ 3 ------"
	./$(APP) ./test/test3 secret > test3_resalt.txt
	@echo "Имена найденных файлов в test3_resalt.txt"
	
	@echo "\n------ ТЕСТ 4 ------"
	./$(APP) ./test/test4 password
	
	@echo "\n------ ТЕСТ 5 ------"
	./$(APP) ./test/test5 "пароль = 123"
	
	

