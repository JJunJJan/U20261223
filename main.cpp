#include <iostream>
#include <conio.h>

using namespace std;

#define MAX_Y_SIZE		10
#define MAX_X_SIZE		10

int Map[MAX_Y_SIZE][MAX_X_SIZE] =
{
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

//M
char MapData[10] = { ' ', '#', };

bool bRunning = true;
bool bBattle = false;

int BattleExcuteTick = 100;
int BattleTickCount = 1;


//
struct FVector2D
{
	int X;
	int Y;
};

//
typedef struct _CharacterInfo
{
	FVector2D Location;
	char Shape;
	int Attack;
	int HP;
	int Defence;
	int Critical;
} FCharacterInfo;

FCharacterInfo PlayerInfo{ 1, 1, 'P' , 30, 100 , 10, 30 };
FCharacterInfo MonsterInfo{ 5 , 1, 'M' , 20, 100 , 5, 20  };

int Key = 0;

int MonterExcuteMoveTick = 15;
int MonsterTickCount = 1;

int NextPlayerX = 0;
int NextPlayerY = 0;
int NextMonsterX = 0;
int NextMonsterY = 0;

//Declare
void Input();
void Render();
void Tick();


int main(int argc, char* argv[])
{

	while (bRunning)
	{
		Input();
		Tick();
		Render();
	}

	return 0;
}

//Implementaion, Define
void Input()
{
	Key = 0;

	if (_kbhit())
	{
		Key = _getch();
		//Tick
		Key = tolower(Key);
	}
}


bool Battle()
{
	cout << "Battle Start!!!!" << endl << endl;
	srand(unsigned int(time(nullptr)));
	while (PlayerInfo.HP > 0 && MonsterInfo.HP > 0)
	{
		BattleTickCount++;
		//cout << BattleTickCount << endl;
		if (BattleTickCount % BattleExcuteTick == 0)
		{
			float PlayerCriticalPercent = 1 + ((float)(rand() % PlayerInfo.Critical) / 100);
			float MonsterCriticalPercent = 1 + ((float)(rand() % MonsterInfo.Critical) / 100);

			//cout << PlayerCriticalPercent << endl;
			//cout << MonsterCriticalPercent << endl;

			int PlayerDamage = (int)(PlayerInfo.Attack * PlayerCriticalPercent) - MonsterInfo.Defence;
			int MonsterDamage = (int)(MonsterInfo.Attack * MonsterCriticalPercent) - PlayerInfo.Defence;
			MonsterInfo.HP -= PlayerDamage;
			PlayerInfo.HP -= MonsterDamage;

			PlayerInfo.HP = PlayerInfo.HP < 0 ? 0 : PlayerInfo.HP;
			MonsterInfo.HP = MonsterInfo.HP < 0 ? 0 : MonsterInfo.HP;

			printf("몬스터에게 %d 대미지!!    몬스터의 체력 : %d \n", PlayerDamage, MonsterInfo.HP);
			printf("플레이어에게 %d 대미지!!    플레이어의 체력 : %d \n", MonsterDamage, PlayerInfo.HP);
			cout << endl;
		}
		

	}
	if (PlayerInfo.HP == 0 && MonsterInfo.HP == 0)
	{
		cout << "무승부!" << endl;
	}
	else if (MonsterInfo.HP == 0)
	{
		cout << "플레이어 승리!!!" << endl;
	}
	else
	{
		cout << "패배!" << endl;
	}
	bBattle = false;
	bRunning = false;

	return false;
}

void Render()
{
	//Render
	system("cls");
	for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
	{
		for (int X = 0; X < MAX_X_SIZE; ++X)
		{
			if (PlayerInfo.Location.X == X &&
				PlayerInfo.Location.Y == Y)
			{
				cout << PlayerInfo.Shape << " ";
			}
			else if (MonsterInfo.Location.X == X &&
				MonsterInfo.Location.Y == Y)
			{
				cout << MonsterInfo.Shape << " ";
			}
			else
			{
				cout << MapData[Map[Y][X]] << " ";
			}
		}
		cout << endl;
	}

	// 배틀
	if (bBattle)
	{
		Battle();
		
	}


	//cout << MonsterInfo.Location.X << ", " << MonsterInfo.Location.Y << endl;
}

void Tick()
{
	NextPlayerX = PlayerInfo.Location.X;
	NextPlayerY = PlayerInfo.Location.Y;
	NextMonsterX = MonsterInfo.Location.X;
	NextMonsterY = MonsterInfo.Location.Y;

	if (Key == 'w')
	{
		NextPlayerY--;
	}
	if (Key == 's')
	{
		NextPlayerY++;
	}
	if (Key == 'a')
	{
		NextPlayerX--;
	}
	if (Key == 'd')
	{
		NextPlayerX++;
	}
	if (Key == 27) //esc
	{
		bRunning = false;
	}

	if (MonsterTickCount % MonterExcuteMoveTick == 0)
	{
		MonsterTickCount = 0;
		int Direction = rand() % 4; // 0 ~ 3

		if (Direction == 0)
		{
			NextMonsterY--;
		}
		else if (Direction == 1)
		{
			NextMonsterY++;
		}
		else if (Direction == 2)
		{
			NextMonsterX--;
		}
		else if (Direction == 3)
		{
			NextMonsterX++;
		}
	}

	//Predict
	if (0 == Map[NextPlayerY][NextPlayerX])
	{
		PlayerInfo.Location.X = NextPlayerX;
		PlayerInfo.Location.Y = NextPlayerY;
	}

	if (0 == Map[NextMonsterY][NextMonsterX])
	{
		MonsterInfo.Location.X = NextMonsterX;
		MonsterInfo.Location.Y = NextMonsterY;
	}

	//충돌판정
	if (MonsterInfo.Location.X == PlayerInfo.Location.X &&
		MonsterInfo.Location.Y == PlayerInfo.Location.Y)
	{
		//Battle
		bBattle = true;
		//bRunning = false;
	}



	MonsterTickCount++;
}
