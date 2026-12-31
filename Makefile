all: main.exe

main.exe: main.o Player.o Bullet.o Enemy.o EnemyManager.o Leaderboard.o
	g++ -o main.exe main.o Player.o Bullet.o Enemy.o EnemyManager.o Leaderboard.o -lraylib -lgdi32 -lwinmm

main.o: main.cpp include/Player.h include/Bullet.h include/Enemy.h include/EnemyManager.h
	g++ -c main.cpp

Player.o: Player.cpp include/Player.h
	g++ -c Player.cpp

Bullet.o: Bullet.cpp include/Bullet.h
	g++ -c Bullet.cpp

Enemy.o: Enemy.cpp include/Enemy.h
	g++ -c Enemy.cpp

EnemyManager.o: EnemyManager.cpp include/EnemyManager.h
	g++ -c EnemyManager.cpp

clean:
	rm -f *.o main.exe

Leaderboard.o: Leaderboard.cpp include/Leaderboard.h
	g++ -c Leaderboard.cpp