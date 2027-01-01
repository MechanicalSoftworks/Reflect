#include "TestStrcuts.h"

int Player::GetOnlineFriendsCount(int const& maxPlayerCount)
{
	return maxPlayerCount;
}

std::string Player::GetId() const
{
	return Id;
}

void Player::PrintHelloWorld()
{
	printf("Hello World!\n");
}

REFLECT_DEFINITIONS(S);
REFLECT_DEFINITIONS(Actor);
REFLECT_DEFINITIONS(Player);
