#include <iostream>
#include <conio.h>
using namespace std;


#define MAX_Y_SIZE 10
#define MAX_X_SIZE 10


int main(int argc, char* argv[])
{

	int Map[MAX_Y_SIZE][MAX_X_SIZE] =
	{
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
	};

	//Monster

	char MapData[10] = { ' ', '#', };
	char MonsterShape = 'M';
	bool bRunning = true;

	int PlayerX = 1;
	int PlayerY = 1;

	int MonsterX = 8;
	int MonsterY = 8;

	srand(unsigned int(time(nullptr)));

	while (bRunning)
	{
		//tick
		
		system("cls");

		//input
		int Key = 0;

		int PlayerNextX = PlayerX;
		int PlayerNextY = PlayerY;

		int MonsterNextX = MonsterX;
		int MonsterNextY = MonsterY;

		//M
		int randomX = (rand() % 2) * 2 - 1;
		int randomY = (rand() % 2) * 2 - 1;

		//cout << randomX<< ", " << randomY << endl;
		if (rand() % 2 == 1)
		{
			MonsterNextX += randomX;
		}
		else
		{
			MonsterNextY += randomY;
		}



		if (_kbhit())
		{
			Key = _getch();
		}

		if (Key == 49)
			PlayerNextX--;
		else if (Key == 50)
			PlayerNextY++;
		else if (Key == 51)
			PlayerNextX++;
		else if (Key == 53)
			PlayerNextY--;


		//render
		if (Map[PlayerNextY][PlayerNextX] == 0)
		{

			PlayerX = PlayerNextX;
			PlayerY = PlayerNextY;
		}
		if (Map[MonsterNextY][MonsterNextX] == 0)
		{

			MonsterX = MonsterNextX;
			MonsterY = MonsterNextY;
		}
		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_X_SIZE; ++X)
			{
				if (PlayerX == X && PlayerY == Y)
				{
					cout << "P" << " ";
				}
				else if (MonsterX == X && MonsterY == Y)
				{
					cout << MonsterShape << " ";
				}
				else
				{
					cout << MapData[Map[Y][X]] << " ";
				}
			}
			cout << endl;
		}

	}





	return 0;
}