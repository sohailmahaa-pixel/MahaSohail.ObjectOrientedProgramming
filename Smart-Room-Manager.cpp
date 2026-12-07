#include<iostream>
#include<string>
#include<fstream>
using namespace std;

class Device
{
	string name;
	bool isOn;
	int brightness;
	bool isLight;

public:
	// Default Constructor
	Device()
	{
		name = "unknown";
		isOn = false;
		brightness = 50;
		isLight = false;
	}

	// Overloaded Constructor
	Device(string n, bool o, bool light, int b)
	{
		name = n;
		isOn = o;
		isLight = light;

		if (isLight)
		{
			if (b >= 0 && b <= 100)
				brightness = b;
			else
				brightness = 50;
		}
		else
			brightness = 0; // irrelevant for non-light devices
	}

	// Destructor
	~Device()
	{
		cout << endl;
	}

	//Setters & Getters
	void setName(string n)
	{
		name = n;
	}

	string getName() const
	{
		return name;
	}

	void setBrightness(int b)
	{
		if (isLight)
		{
			if (b >= 0 && b <= 100)
				brightness = b;
			else
				cout << "Invalid Brightness!" << endl;
		}
		else
			cout << "Brightness not applicable for this device!" << endl;
	}

	int getBrightness() const
	{
		return isLight ? brightness : 0;
	}

	void turnOn()
	{
		isOn = true;
	}

	void turnOff()
	{
		isOn = false;
	}

	bool getStatus() const
	{
		return isOn;
	}
	bool getIsLight() const
	{
		return isLight;
	}

	//Display Function
	void showInfo() const
	{
		cout << "Name: " << name << endl;
		cout << "Status: " << (isOn ? "ON" : "OFF") << endl;

		if (isLight)
		{
			cout << "Brightness: " << brightness << endl;

		}
		cout << endl;
	}
};

class Room
{
	string roomName;
	Device devices[5];
	int count;

public:
	// Constructor
	Room(string name)
	{
		roomName = name;
		count = 0;
	}

	// Destructor
	~Room()
	{
		cout << endl;
	}

	// Member Functions including Setters & Getters
	void addDevice(Device d)
	{
		if (count < 5)
		{
			devices[count] = d;
			count++;
			cout << "Device added successfully! " << endl;
		}
		else
		{
			cout << "ROOM FULL! No devices can be added now. " << endl;
		}

	}

	void showAllDevices() const
	{
		if (count == 0)
		{
			cout << "No devices in the room!" << endl;
			return;
		}

		for (int i = 0; i < count; i++)
		{
			devices[i].showInfo();
		}
	}

	int findDevice(string name)
	{
		for (int i = 0; i < count; i++)
		{
			if (devices[i].getName() == name)
				return i;
		}
		return -1;
	}

	void toggleDevice(string name)
	{
		int index = findDevice(name);

		if (index != -1)
		{
			if (devices[index].getStatus())
				devices[index].turnOff();
			else
				devices[index].turnOn();

			cout << "Device toggled successfully!!" << endl;
		}
		else
		{
			cout << "DEVICE NOT FOUND :( !" << endl;
		}
	}

	void setDeviceBrightness(string name, int brightness)
	{
		int index = findDevice(name);

		if (index != -1)
		{
			devices[index].setBrightness(brightness);
		}
		else
		{
			cout << "DEVICE NOT FOUND :( !" << endl;
		}
	}

	void loadDevicesFromFile()
	{
		ifstream fin("myDEVICES.txt");

		if (!fin)
		{
			cout << "File not found!" << endl;
			return;
		}

		cout << "File opened successfully!" << endl;

		string n;
		bool o, l;
		int b;

		while (fin >> n >> o >> l >> b)
		{
			if (count < 5)
				devices[count++] = Device(n, o, l, b);
		}

		fin.close();
	}
	void saveAllDevicesToFile()
	{
		ofstream fout("myDEVICES.txt");

		for (int i = 0; i < count; i++)
		{
			fout << devices[i].getName() << " "
				<< devices[i].getStatus() << " "
				<< devices[i].getIsLight() << " "
				<< devices[i].getBrightness() << endl;
		}

		fout.close();
	}


};








int main()
{
	Room myRoom("Smart Living Room");
	myRoom.loadDevicesFromFile();

	int choice;

	do
	{
		cout << " - SMART ROOM MANAGER -" << endl;
		cout << "1. Add a Device. " << endl;
		cout << "2. Show All Devices. " << endl;
		cout << "3. Turn Device ON/OFF. " << endl;
		cout << "4. Change Brightness. " << endl;
		cout << "5. Exit! " << endl;
		cout << endl;
		cout << "Enter choice: ";
		cin >> choice;

		

		if (choice == 1)
		{
			string name;
			bool status;
			bool isLight;
			int brightness = 0;

			cin.ignore();  

			cout << "Enter Device Name: ";
			getline(cin, name);

			cout << "Is device ON? (1 for Yes, 0 for No): ";
			cin >> status;

			cout << "Is this device a Light? (1 for Yes, 0 for No): ";
			cin >> isLight;

			if (isLight)
			{
				cout << "Enter Brightness (0-100): ";
				cin >> brightness;
			}

			cin.ignore();

			Device d(name, status, isLight, brightness);
			myRoom.addDevice(d);
			myRoom.saveAllDevicesToFile();
		}
		else if (choice == 2)
		{
			myRoom.showAllDevices();
		}
		else if (choice == 3)
		{
			string name;
			cin.ignore();

			cout << "Enter Device Name: ";
			getline(cin, name);

			myRoom.toggleDevice(name);
		}
		else if (choice == 4)
		{
			string name;
			int brightness;

			cin.ignore();

			cout << "Enter Device Name: ";
			getline(cin, name);

			cout << "Enter New Brightness (0-100): ";
			cin >> brightness;

			cin.ignore();

			myRoom.setDeviceBrightness(name, brightness);
		}
		else if (choice == 5)
		{
			cout << "Exiting Program...." << endl;
		}
		else
		{
			cout << "INVALID CHOICE :( " << endl;
		}

	} while (choice != 5);

	return 0;
}