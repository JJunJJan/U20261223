#include <iostream>
using namespace std;

int main()
{

	float PlayerHP = 100;
	float MonsterHP = 100;
	float PlayerAttack = 30;
	float MonsterAttack = 20;
	int Type = 0;

	

	while ( PlayerHP > 0 && MonsterHP > 0 )
	{
		srand((unsigned int)time(nullptr));
		cout << endl;
		cout << "Player HP는" << PlayerHP << "입니다." << endl;
		cout << "Monster HP는 " << MonsterHP << "입니다." << endl;
		cout << endl;
		cout << "1 : Attack, 2 : Defense ?" << endl;

		//input
		cin >> Type;

		float PlayerPercent = (float)(rand() % 100 + 1) / 100.0f;
		float MonsterPercent = (float)(rand() % 100 + 1) / 100.0f;
		int PlayerType = Type;
		int MonsterType = rand() % 2 + 1;
		float AdditiveEffect = 0.3f;

		if (PlayerType == 2)
		{
			cout << "플레이어 방어!" << endl;
			PlayerPercent = 0;
			MonsterPercent *= 0.7f;
		}
		if (MonsterType == 2)
		{
			cout << "몬스터 방어!" << endl;
			MonsterPercent = 0;
			PlayerPercent *= 0.7f;
		}

		float RealPercent = (1.0f - AdditiveEffect);
		int MonsterDamage = (int)(PlayerAttack * PlayerPercent * RealPercent);
		int PlayerDamage = (int)(MonsterAttack * MonsterPercent * RealPercent);

		MonsterHP -= (int)(PlayerAttack * PlayerPercent);
		PlayerHP -= (int)(MonsterAttack * MonsterPercent);

		if (PlayerType == 1)
		{
			cout << "플레이어가 몬스터에게 " << (int)(PlayerAttack * PlayerPercent) << "피해를 줌!" << endl;
		}

		if (MonsterType == 1)
		{
			cout << "몬스터가 플레이어에게 " << (int)(MonsterAttack * MonsterPercent) << "피해를 줌!" << endl;
		}
		
		cout << endl;


	}
	
	// (0보다 작은가) ? //(맞다면)  0    // (아니라면) : ~~
	PlayerHP = PlayerHP < 0 ? 0 : PlayerHP;
	MonsterHP = MonsterHP < 0 ? 0 : MonsterHP;

	if (PlayerHP == 0 && MonsterHP == 0)
	{
		cout << "무승부!!!" << endl;
	}
	else if( PlayerHP == 0 )
	{
		cout << "플레이어 패배!!!" << endl;
	}
	else
	{
		cout << "플레이어 승리!!!" << endl;
	}
	cout << endl;



	return 0;
}

