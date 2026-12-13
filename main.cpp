//code header
/*
        Author(s): Haseeb Rehman, Student 2, Student 3, Student 4
        Description: This program will implement a students' grade system.
        It will display many operations in order to prompt the user to:
                1. Display list of students' information
                2. Add new Student
                3. Update existing student
                4. Print statistics of students' exam scores
                5. Exit Program
        Tasks:
                1. Design Document --> Haseeb Rehman, Student 2, Student 3, Student 4
                2. Add and update student information --> Student 2, Student 3
                3. Display student information --> Student 2
                4. print statistics of exams --> Student 4
                5. Invalid inputs, exit program, and debugging/conformity check --> Haseeb Rehman
*/
#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>


using namespace std;

int main() {
        //Step 1: Declare variables to store grade info.
        //store arrays for ID, names, and scores
        long id[50];
        string firstName[50];
        string lastName[50];
        float scores[50][3]; //2D array for storing 3 scores
        int StudentNum = 0; //needed to keep track of number of students

        //declare choice for menu options
        int choice;

        //need to make sure grades are 2 decimal places cout << fixed  << setprecision(2);
        cout << fixed << setprecision(2);

        cout << "+------------------------------------------------------+" << endl;
        cout << "|        Student Grade & Exam Statistics System        |" << endl;
        cout << "|          Developed by Haseeb Rehman & Team           |" << endl;
        cout << "+------------------------------------------------------+" << endl;
//Continue displaying the menu using loop until 5th option is selected
        //Use a do-while loop because menu items need to be iterated once
        do {
                cout << "******************** Menu *********************" << endl;
                cout << "|  1. Display list of students' information   |" << endl;
                cout << "|  2. Add student information                 |" << endl;
                cout << "|  3. Update student's information            |" << endl;
                cout << "|  4. Print statistics of student' exam scores|" << endl;
                cout << "|  5. Exit Program                            |" << endl;
                cout << "***********************************************" << endl;

                cin >> choice; //Allow user to choose option
                if (choice <1 || choice > 5){
                    cout << "Invalid selection. Please enter choice 1 - 5." << endl;
                    continue;
                } //redisplay menu

                // Display Student informationn
                if (choice == 1){
                        //Default if student info.does not exist
                        if (StudentNum == 0) {
                                cout << "Empty list of students." << endl;
                        }
                        //layout of student info
                        else {
                                cout << "************* Students Information **************" << endl;
                                cout << "ID  First Name   Last name  Exam1  Exam2  Exam3" << endl;
                                cout << "__________________________________________________" << endl;

                                for (int i = 0; i < StudentNum; ++i) {
                                        cout << id[i] << " "
                                        << firstName[i] << " "
                                        << lastName[i] << " "
                                        << scores[i][0] << " "
                                        << scores[i][1] << " "
                                        << scores[i][2] << endl;
                                }
                        }
                }
 //Add student information
 //use branches to add information
    else if (choice == 2) {
       //declare id and bool for if user is found
      long newID;
      bool found = false;

      //display and prompt user to add info.
      cout << "Enter student's information" << endl;
      cout << "ID: ";
      while (!(cin >> newID)) { //invalid input
          cout << "Invalid ID. Enter a number. \n";
          cin.clear();
          cin.ignore(1000, '\n');
          }


      //Use for loop to check if there is an existing ID
      for (int i = 0; i < StudentNum; ++i) {
         if (id[i] == newID) {
           found = true;
          break; //break to terminate early
         }
      }

      //If statement for not adding existing student
      if (found){
      cout << "Student with ID " << newID
      << " already exists. Please enter unique student ID."
      << endl;
      }
      else {
         //Store the student's new ID
         id[StudentNum] = newID;

         //cin will leave a newline
         //Use ignore() for the newline
         cin.ignore();

         //Read names
         cout << "First name: ";
         //use getline to read in multiple words
         getline(cin, firstName[StudentNum]);
         cout << "Last Name: ";
         getline(cin, lastName[StudentNum]);

         //Read in student exam scores
         cout << "Exam 1 score: " << endl;
          while (!(cin >> scores[StudentNum][0])){ //invalid input
          cout << "Invalid. Enter a number. \n";
          cin.clear();
          cin.ignore(1000, '\n');
          }

         cout << "Exam 2 score: " << endl;
          while (!(cin >> scores[StudentNum][1])){ //invalid input
          cout << "Invalid. Enter a number. \n";
          cin.clear();
          cin.ignore(1000, '\n');
          }
         cout << "Exam 3 score: " << endl;
          while (!(cin >> scores[StudentNum][2])){ //invalid input
          cout << "Invalid. Enter a number. \n";
          cin.clear();
          cin.ignore(1000, '\n');
          }

         //increment the number of students
         StudentNum++;

         //display new ID
         cout << "New student with ID " << newID << " added."
         << endl;
     }
 }
//Update existing student
else if (choice == 3)
{
    //error if there are no students to update
    if (StudentNum == 0)
    {
        cout << "Error: The student list is empty. Nothing to update." << endl;
    }
    else
    {
        long searchID;        //ID of the student to update
        int foundIndex = -1;  //index of the matching student (-1 = not found)

        cout << "Enter the student ID to update: ";
        cin >> searchID;

        //sequential search for the student ID
        for (int i = 0; i < StudentNum; i++)
        {
            if (id[i] == searchID)
            {
                foundIndex = i;
                break;
            }
        }

        if (foundIndex == -1)
        {
            cout << "Student with ID " << searchID << " was not found." << endl;
        }
        else
        {
            cin.ignore();  //clear leftover newline before getline

          //read new data for everything except the ID
            cout << "Enter new first name: ";
            getline(cin, firstName[foundIndex]);
            cout << "Enter new last name: ";
            getline(cin, lastName[foundIndex]);

            for (int j = 0; j < 3; j++)
            {
                cout << "Enter new score for exam " << (j + 1) << ": ";
                cin >> scores[foundIndex][j];
            }

            cout << "Student " << searchID << "'s information has been updated." << endl;
        }
    }
}
//Print statistics of students exam scores
else if (choice == 4)
{
    //Check if there are any students
    if (StudentNum == 0)
    {
        cout << "Error: Student list is empty. "
             << "No statistics to display." << endl;
    }
    else
    {
        //Variables for overall exam statistics
        float totalSum = 0.0;
        float overallMin = scores[0][0];
        float overallMax = scores[0][0];

        //Display heading
        cout << "\n************ Students' Exam Statistics ************" << endl;

        cout << left << setw(15) << "Name" << setw(15) << "Mean" << setw(15) << "Minimum" << setw(15) << "Maximum" << endl;

        cout << "---------------------------------------------------" << endl;

        //Calculate statistics for each student
        for (int i = 0; i < StudentNum; i++)
        {
            //Initialize student statistics
            float studentSum = 0.0;
            float studentMin = scores[i][0];
            float studentMax = scores[i][0];

            //Process the student's three exam scores
            for (int j = 0; j < 3; j++)
            {
                studentSum += scores[i][j];

                //Find the students minimum score
                if (scores[i][j] < studentMin)
                {
                    studentMin = scores[i][j];
                }

                //Find the students maximum score
                if (scores[i][j] > studentMax)
                {
                    studentMax = scores[i][j];
                }

                //Add score to overall total
                totalSum += scores[i][j];

                //Update overall minimum
                if (scores[i][j] < overallMin)
                {
                    overallMin = scores[i][j];
                }

                //Update overall maximum
                if (scores[i][j] > overallMax)
                {
                    overallMax = scores[i][j];
                }
            }

            //Calculate students average
            float studentAverage = studentSum / 3.0;

            //Display this students statistics
            cout << left << setw(15) << (firstName[i] + " "+ lastName [i])
                << setw(15) << studentAverage
                << setw(15) << studentMin
                << setw(15) << studentMax << endl;
        }

        //Calculate average across all exam scores
        float overallAverage = totalSum / (StudentNum * 3);
        float examMean[3];
        float examMin[3];
        float examMax[3];

        //Compute exam statistics
        for (int j = 0; j < 3; j++) {
            float sum = 0;
            examMin[j] = scores[0][j];
            examMax[j] = scores[0][j];

        for (int i = 0; i < StudentNum; i++) {
            float s = scores[i][j];
            sum += s;
            if (s < examMin[j]) examMin[j] = s;
            if (s > examMax[j]) examMax[j] = s;
        }
        examMean[j] = sum / StudentNum;
    }
        //Display exam statistics
        cout << "\n************ Statistics of Exams ************" << endl;
        cout << left << setw(20) << "Mean";
        cout << left << setw(20) << "Minimum";
        cout << left << setw(20) << "Maximum" << endl;
        cout << "------------------------------------------------" << endl;

        for (int j = 0; j < 3; j++) {
            cout << left << setw(10) << (j + 1)
                << setw(10) << examMean[j]
                << setw(10) << examMin[j]
                << setw(10) << examMax[j]
               << endl;
        }
    }
}
//Exit program
 else if (choice == 5) {
     cout << "Thank you for using this program. Goodbye!" << endl;
}
} while (choice != 5);
 return 0;
}
