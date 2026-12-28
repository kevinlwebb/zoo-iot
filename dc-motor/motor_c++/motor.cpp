 /**********************************************************************
* Filename    : motor.cpp
* Description : Controlling a motor.
* Author      : Kevin
* E-mail      : kevinlwebb03@gmail.com
* Date        : 2019/05/25
**********************************************************************/
#include <wiringPi.h>
#include  <stdio.h>

#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

#include <chrono>
#include <thread>
using namespace std::this_thread; // sleep_for, sleep_until
using namespace std::chrono; // nanoseconds, system_clock, seconds

#include <bits/stdc++.h>  // string type
using namespace std; 

#include <vector>
#include <iostream>
#include <ctime>


#define MotorPin1    0
#define MotorPin2    2
#define MotorEnable  1


class Motor 
{ 
    public: 
    int time; 
      
    //Default Constructor 
    Motor() 
    { 
        cout << "Default Constructor called" << endl;  
        time=1000; 
    } 
      
    //Parametrized Constructor 
    Motor(int x) 
    { 
        cout << "Parametrized Constructor called" << endl; 
        time=x; 
    } 

    void run() 
    { 
        digitalWrite(MotorEnable, HIGH);
        digitalWrite(MotorPin1, HIGH);
        digitalWrite(MotorPin2, LOW);
        sleep_for(milliseconds(time));

        digitalWrite(MotorEnable, LOW);
        sleep_for(milliseconds(time));

        digitalWrite(MotorEnable, HIGH);
        digitalWrite(MotorPin1, LOW);
        digitalWrite(MotorPin2, HIGH);
        sleep_for(milliseconds(time));

        digitalWrite(MotorEnable, LOW);
        sleep_for(milliseconds(time));

    } 

    void run(int input_time) 
    { 
        digitalWrite(MotorEnable, HIGH);
        digitalWrite(MotorPin1, HIGH);
        digitalWrite(MotorPin2, LOW);
        sleep_for(milliseconds(input_time));

        digitalWrite(MotorEnable, LOW);
        sleep_for(milliseconds(input_time));

        digitalWrite(MotorEnable, HIGH);
        digitalWrite(MotorPin1, LOW);
        digitalWrite(MotorPin2, HIGH);
        sleep_for(milliseconds(input_time));

        digitalWrite(MotorEnable, LOW);
        sleep_for(milliseconds(input_time));

    } 

}; 

struct Date {

    int second;
    int minute;
    int hour;
    int day;
    int month;
    int year;

};


class ScheduleManager
{
    public:
    vector<Date> schedule;

    void getCurrentTime(){

        time_t rawtime;
        struct tm * timeinfo;
        char buffer[80];
        time (&rawtime);
        timeinfo = localtime(&rawtime);
        strftime(buffer, sizeof(buffer),"%d-%m-%Y-%H-%M-%S", timeinfo);
        string str(buffer);
        cout << "Current time: " << str << endl;

        string s = str;
        string delimiter = "-";
        size_t pos = 0;
        string token;
        while ((pos = s.find(delimiter)) != string::npos){
            token = s.substr(0,pos);
            //cout << token << endl;
            s.erase(0,pos + delimiter.length());
        }
        //cout << s << endl;

    }

    void addDateTime(string date){

        string s = date;
        cout << "Added time: " << s << endl;
        string delimiter = "-";
        size_t pos = 0;
        string token;

        pos = s.find(delimiter);
        token = s.substr(0,pos);
        int day =  stoi(token);
        s.erase(0,pos + delimiter.length());

        pos = s.find(delimiter);
        token = s.substr(0,pos);
        int month =  stoi(token);
        s.erase(0,pos + delimiter.length());

        pos = s.find(delimiter);
        token = s.substr(0,pos);
        int year =  stoi(token);
        s.erase(0,pos + delimiter.length());

        pos = s.find(delimiter);
        token = s.substr(0,pos);
        int hour = stoi(token);
        s.erase(0,pos + delimiter.length());

        pos = s.find(delimiter);
        token = s.substr(0,pos);
        int minute =  stoi(token);
        s.erase(0,pos + delimiter.length());


        int second = stoi(s);

        Date date1 {second, minute, hour, day, month, year};

        schedule.push_back(date1);
    }

    void printSchedule(){

        int n = static_cast<int>(schedule.size());
        cout << "Dates" << endl;
        for (int i=0; i<n; i++){
            cout << "printSchedule" << endl;
            cout << "Day: " << schedule[i].day << ", Month: " << schedule[i].month << endl; 
        }

    }

    void run(Motor &motor1){

        while(1){
            cout << "Another Loop " << endl;
            time_t rawtime;
            struct tm * timeinfo;
            char buffer[80];
            time (&rawtime);
            timeinfo = localtime(&rawtime);
            strftime(buffer, sizeof(buffer),"%d-%m-%Y-%H-%M-%S", timeinfo);
            string str(buffer);
            cout << "Current time: " << str << endl;

            string s = str;

            string delimiter = "-";
            size_t pos = 0;
            string token;

            pos = s.find(delimiter);
            token = s.substr(0,pos);
            int day =  stoi(token);
            s.erase(0,pos + delimiter.length());

            pos = s.find(delimiter);
            token = s.substr(0,pos);
            int month =  stoi(token);
            s.erase(0,pos + delimiter.length());

            pos = s.find(delimiter);
            token = s.substr(0,pos);
            int year =  stoi(token);
            s.erase(0,pos + delimiter.length());

            pos = s.find(delimiter);
            token = s.substr(0,pos);
            int hour = stoi(token);
            s.erase(0,pos + delimiter.length());

            pos = s.find(delimiter);
            token = s.substr(0,pos);
            int minute =  stoi(token);
            s.erase(0,pos + delimiter.length());


            int second = stoi(s);

            Date current_time {second, minute, hour, day, month, year};



            int n = static_cast<int>(schedule.size());
            for (int i=0; i<n; i++){
                cout << "run manager" << endl;
                cout << "Day: " << schedule[i].day << ", Month: " << schedule[i].month << endl;
                if (current_time.day+(current_time.month*100) > schedule[i].day+(schedule[i].month*100)){
                //if(1>0){
                    schedule.erase (schedule.begin()+i);
                    //motor1.run();
                }
            }

        }


    }

};

void my_handler(int s){
        printf("Caught signal %d\n",s);
        digitalWrite(MotorPin1, LOW);
        digitalWrite(MotorPin2, LOW);
        digitalWrite(MotorEnable, LOW);
        exit(1); 

}


int main(int argc,char** argv)
{

        // Motor class test 
        Motor motor1; 
        Motor motor2(500);
        cout << "Motor time is: " << motor1.time << " milliseconds."  << endl; 
        cout << "Motor time is: " << motor2.time << " milliseconds."  << endl;


        // Wiring Pi Setup
        if(wiringPiSetup() == -1){ //when initialize wiring failed,print messageto screen
		printf("setup wiringPi failed !");
		return 1; 
	}

	pinMode(MotorPin1, OUTPUT);
	pinMode(MotorPin2, OUTPUT);
	pinMode(MotorEnable, OUTPUT);


        // Control+C Setup
	struct sigaction sigIntHandler;

        sigIntHandler.sa_handler = my_handler;
        sigemptyset(&sigIntHandler.sa_mask);
        sigIntHandler.sa_flags = 0;

        sigaction(SIGINT, &sigIntHandler, NULL);


        ScheduleManager sm1;
        sm1.getCurrentTime();
        sm1.addDateTime("28-05-2019-17-22-58");
	sm1.addDateTime("21-05-2019-17-22-58");
        sm1.printSchedule();
        sm1.run(motor1);
        return 0;
}
