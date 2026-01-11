#include <iostream>
#include <windows.h>
#include <ctime>
#include <string>

using namespace std;

class TimeUtilities {
public:
    tm* getCurrentTime() {
        time_t now = time(0);
        return localtime(&now);
    }

    string getFormattedTime() {
        time_t now = time(0);
        return ctime(&now);
    }
};

class SystemUtilities {
public:
    void openNotepad() {
        STARTUPINFO startInfo = {0};
        PROCESS_INFORMATION processInfo = {0};
        CreateProcess(TEXT("C:\\Windows\\notepad.exe"), NULL, NULL, NULL, FALSE, 0, NULL, NULL, &startInfo, &processInfo);
    }

    void openBrowser(const string& url) {
        string command = "start " + url;
        system(command.c_str());
    }
};

class Chatbot {
private:
    string password = "prasan";
    string command;

    void speak(const string& phrase) {
        string command = "espeak \"" + phrase + "\"";
        system(command.c_str());
    }

    void wishMe() {
        TimeUtilities timeUtil;
        tm* timeInfo = timeUtil.getCurrentTime();

        if (timeInfo->tm_hour < 12) {
            cout << "Good Morning Boss" << endl;
            speak("Good Morning Boss");
        } else if (timeInfo->tm_hour >= 12 && timeInfo->tm_hour <= 16) {
            cout << "Good Afternoon Boss" << endl;
            speak("Good Afternoon Boss");
        } else if (timeInfo->tm_hour > 16 && timeInfo->tm_hour < 24) {
            cout << "Good Evening Boss" << endl;
            speak("Good Evening Boss");
        }
    }

    void dateTime() {
        TimeUtilities timeUtil;
        string dt = timeUtil.getFormattedTime();
        cout << "The date and time is " << endl << dt << endl;
    }

    bool validatePassword() {
        string inputPassword;
        cout << "=======================\n";
        cout << "| ENTER YOUR PASSWORD |\n";
        cout << "=======================\n\n";
        speak("Enter your password");

        cin >> inputPassword;
        return inputPassword == password;
    }

    void processCommand() {
        TimeUtilities timeUtil;
        SystemUtilities sysUtil;

        do {
            cout << "\n<==================================================================================================>\n\n";
            cin.ignore();
            cout << "T at your service....\n\n";
            speak("T at your service");

            cout << "Your query ===> ";
            getline(cin, command);

            cout << endl;
            cout << "Here is the result for your query ===> ";

            if (command == "hi" || command == "hey" || command == "hello") {
                cout << "Hello Boss....." << endl;
                speak("Hello Boss");
            } else if (command == "bye" || command == "stop" || command == "exit") {
                cout << "Good Bye sir, have a nice day!!!!" << endl;
                speak("Good Bye sir, have a nice day");
                exit(0);
            } else if (command == "who are you" || command == "tell me about yourself" || command == "about") {
                cout << "I'm a chatbot that will assist you at any task you do!!!" << endl;
                speak("I am a chatbot that will assist you at any task you do");
            } else if (command == "how are you" || command == "whats up" || command == "how is your day") {
                cout << "I'm good sir, tell me how can I help you.." << endl;
                speak("I'm good sir, tell me how can I help you");
            } else if (command == "time" || command == "date") {
                dateTime();
            } else if (command == "open notepad") {
                cout << "Opening notepad....." << endl;
                speak("Opening notepad");
                sysUtil.openNotepad();
            } else if (command == "open google") {
                cout << "Opening Google....." << endl;
                speak("Opening Google");
                sysUtil.openBrowser("https://www.google.com");
            } else if (command == "open youtube") {
                cout << "Opening YouTube....." << endl;
                speak("Opening YouTube");
                sysUtil.openBrowser("https://www.youtube.com");
            } else if (command == "open instagram") {
                cout << "Opening Instagram....." << endl;
                speak("Opening Instagram");
                sysUtil.openBrowser("https://www.instagram.com");
            } else if (command == "open facebook") {
                cout << "Opening Facebook....." << endl;
                speak("Opening Facebook");
                sysUtil.openBrowser("https://www.facebook.com");
            } else {
                cout << "Sorry, could not understand your query. Please try again!!!" << endl;
                speak("Sorry, could not understand your query. Please try again");
            }

        } while (true);
    }

public:
    void start() {
        system("cls");

        cout << "\t\t\t<============================================= W E L C O M E ==========================================>\n";
        cout << "\t\t\t<============================================= I'M A VIRTUAL ASSISTANT ==========================================>\n";
        cout << "\t\t\t<============================================= MY NAME IS T ==========================================>\n";
        cout << "\t\t\t<============================================= I'M HERE TO HELP YOU ==========================================>\n\n";

        while (true) {
            if (validatePassword()) {
                cout << "\n<==================================================================================================>\n\n";
                wishMe();
                processCommand();
            } else {
                system("cls");

                cout << "\t\t\t<============================= W E L C O M E=============================>\n";
                cout << "\t\t\t<============================= I'M VIRTUAL ASSISTANT =============================>\n";
                cout << "\t\t\t<============================= MY NAME IS T =============================>\n";
                cout << "\t\t\t<============================= I'M HERE TO HELP YOU AND MAKE YOUR LIFE EASY =============================>\n\n";

                cout << "======================\n";
                cout << "X Incorrect Password X\n";
                cout << "======================\n\n";
                speak("Incorrect Password, Please enter the correct password");
            }
        }
    }
};

int main() {
    Chatbot assistant;
    assistant.start();
    return 0;
}
