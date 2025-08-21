#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

namespace {
	const string GOLD = "GOLD";
	const string SILVER = "SILVER";
	const string NORMAL = "NORMAL";
	const string WEDNESDAY = "wednesday";
	const string SATURDAY = "saturday";
	const string SUNDAY = "sunday";

	const int BONUS_POINTS = 10;
	const int TRAININGDAY_POINTS = 3;
	const int WEEKEND_POINTS = 2;
	const int NORMAL_POINTS = 1;

	const int INPUT_SIZE = 500;
}

class UserInfo {
public:
	string name;
	int points;
	string grade;
	int days;
	int trainingDay;
	int weekend;

	UserInfo(string userName) {
		name = userName;
		points = days = trainingDay = weekend = 0;
		grade = NORMAL;
	}
};

struct Input {
	string userName;
	string week;
};

map<string, int> idMap;
map<int, UserInfo*> userMap;
int id_cnt = 0;

int getUserId(const string userName) {
	if (idMap.count(userName) == 0) {
		idMap.insert({ userName, ++id_cnt });
		userMap.insert({ id_cnt, new UserInfo(userName)});
	}

	return idMap[userName];
}

void printPlayerInfo(UserInfo* userInfo) {
	cout << "NAME : " << userInfo->name << ", ";
	cout << "POINT : " << userInfo->points << ", ";
	cout << "GRADE : " << userInfo->grade << "\n";
}

void printRemovedPlayer() {
	std::cout << std::endl;
	std::cout << "Removed player" << std::endl;
	std::cout << "==============" << std::endl;

	for (int userId = 1; userId <= id_cnt; userId++) {
		UserInfo* userInfo = userMap[userId];

		if (userInfo->grade != NORMAL)
			continue;

		if (userInfo->trainingDay != 0 || userInfo->weekend != 0)
			continue;
		
		std::cout << userInfo->name << std::endl;
	}
}


string decideGrade(UserInfo* userInfo) {
	string grade = NORMAL;

	if (userInfo->points >= 50) {
		grade = GOLD;
	}
	else if (userInfo->points >= 30) {
		grade = SILVER;
	}

	return grade;
}

void calculatePoint(Input input) {

	int userId = getUserId(input.userName);
	UserInfo *userInfo = userMap[userId];

	if (input.week == WEDNESDAY) {
		userInfo->trainingDay++;
		userInfo->points += TRAININGDAY_POINTS;
	}
	else if (input.week == SATURDAY || input.week == SUNDAY) {
		userInfo->weekend++;
		userInfo->points += WEEKEND_POINTS;
	}
	else {
		userInfo->points += NORMAL_POINTS;
	}
	
}

Input tokenizeInput(ifstream &fin) {
	Input info;
	fin >> info.userName >> info.week;
	return info;
}

void attendanceManger() {

	ifstream fin{ "attendance_weekday_500.txt" };
	for (int i = 0; i < INPUT_SIZE; i++) {
		calculatePoint(tokenizeInput(fin));
	}

	for (int userId = 1; userId <= id_cnt; userId++) {
		UserInfo* userInfo = userMap[userId];

		if (userInfo->trainingDay >= 10)
			userInfo->points += BONUS_POINTS;

		if (userInfo->weekend >= 10)
			userInfo->points += BONUS_POINTS;

		userInfo->grade = decideGrade(userInfo);
		printPlayerInfo(userInfo);
	}

	printRemovedPlayer();
}

#ifdef _DEBUG
#include "gmock/gmock.h"

int main(void) {
	::testing::InitGoogleMock();
	return RUN_ALL_TESTS();
}
#else

int main() {
	attendanceManger();
}
#endif