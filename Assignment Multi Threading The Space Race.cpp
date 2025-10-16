// Assignment Multi Threading The Space Race.cpp : This file contains the 'main' function. Program execution begins and ends there.
//Code will be using Multi threading to do a rocket launch simualation
//Amador Leon 7/28/25

#include <iostream>
#include <thread> //This will allow to create and manage threads
#include <chrono> //This will give the functions for time durations and clocks
#include <mutex> //This will allow code to use mutex and lock_guard to controll access to shared resources
#include <atomic> //This will provide atomic functions that will help ensure multiple threads can be used
using namespace std;

//Mutex will prevent multiple rockets from launching at once
mutex launchMutex;

//This atomic boolean will signal abort accross the threads
atomic<bool> abortLaunches(false);

//Function will simulate a launching of a single rocket
void launchRocket(int rocketID) {
    //Lock_guard will lock the launch sequence to avoid overlaooing launches of rockets
    lock_guard<mutex> lock(launchMutex);

    //This will check if any aborts were issued
    if (abortLaunches.load()) {
        cout << "[Rocket Pad] LAUNCH ABORTED! Rocket #" << rocketID << " will not launch.\n";
        return;
    }
    cout << "[Rocket Pad] Launching Rocket #" << rocketID << "...\n";
}

//This function will simulate the Space Cadet taking over launch duties
void spaceCadetLaunchControl() {
    for (int i = 2; i <= 10; i++) { //Will start from Rocket #2
        //will check if an abort has occured
        if (abortLaunches.load()) {
            cout << "[Space Cadet] Launch sequence aborted by the Main Base. NO MORE ROCKETS WILL BE LAUNCHED!\n";
            break;
        }
        this_thread::sleep_for(chrono::seconds(3)); //Had to use other resource to figure out how to use have code wait 3 seconds between the launches
        thread t(launchRocket, i); //Will launch a new thread for each rocket
        t.join(); //Wait for each rocket to finish before starting the next launch
    }
}

//Function will simulate the Main BAse issuing a emegency abort
void abortFromMainBase() {
    this_thread::sleep_for(chrono::seconds(6)); //Will wait before aborting
    abortLaunches.store(true); //Will set the abort flag
    cout << "\n[Main Base] EMERENCY ABORT! ALL FURTHER LAUNCHES HAVE NOW BEEN CANCELLED!\n";
}

int main()
{
    cout << "[Main Base] Initializing Rocket Launch Sequence...\n";

    //THe first rocket will be launched directly by main base
    thread t1(launchRocket, 1);
    t1.join(); //Will wait for the first rocket to launch

    cout << "\n[Main Base] Launch controll now transferring to Space Cadet...\n";

    //Start the Space Cadet and Abort Threads
    thread cadet(spaceCadetLaunchControl);
    thread abortThread(abortFromMainBase);

    //Code needs to wait for both threads to complete before continuing
    cadet.join();
    abortThread.join();

    cout << "\n[Main Base] MISSION HAS BEEN COMPLETE. Standing by for further instructions.\n";
    return 0;
}