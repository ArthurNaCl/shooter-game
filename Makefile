build/shooter: build/main.o build/utils.o build/alien.o build/entity.o build/player.o build/spit.o
	g++ build/main.o build/utils.o build/alien.o build/entity.o build/player.o build/spit.o -o build/shooter -lraylib

build/main.o: src/main.cpp include/config.h include/player.h
	g++ -c src/main.cpp -Iinclude -o build/main.o

build/utils.o: src/utils.cpp
	g++ -c src/utils.cpp -Iinclude -o build/utils.o

build/alien.o: src/alien.cpp include/config.h include/utils.h include/entity.h include/alien.h include/player.h 
	g++ -c src/alien.cpp -Iinclude -o build/alien.o

build/entity.o: src/entity.cpp include/entity.h
	g++ -c src/entity.cpp -Iinclude -o build/entity.o

build/player.o: src/player.cpp include/config.h include/entity.h include/player.h include/spit.h
	g++ -c src/player.cpp -Iinclude -o build/player.o

build/spit.o: src/spit.cpp include/config.h include/entity.h include/spit.h
	g++ -c src/spit.cpp -Iinclude -o build/spit.o

clear:
	rm build/*