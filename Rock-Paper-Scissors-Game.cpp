#include <iostream>
#include <cstring>

using namespace std;

class Player { //abstract  class
	string name;
	int score;
public:
	Player() {
		name = " ";
		score = 0;
	}
	Player(string playername) {
		name = playername;
	}

	virtual string makeChoice() = 0;

	virtual ~Player() {}
};

class HumanPlayer : public Player {
public:
	HumanPlayer() {}

};

class ComputerPlayer :public Player {  //abstract class
public:
	virtual string makeChoice() = 0;

	virtual ~ComputerPlayer() {}

};

class EasyComputer : public ComputerPlayer {

};

class MediumComputer : public ComputerPlayer {

};

class HardComputer :public ComputerPlayer {

};

class game {

};
int main() {

}