/* 
Author: Joshua Erwin 
Date: 11/16/2021
Instructor: Dr. Shrestha
Description: A code that will keep track of grades of students using structures and files
*/
#include "grades_project_header.h"

int main()
{
	//This is the openning block to show that I am the writer of this code.
	cout<<"+-------------------------------------------------+"<<endl;
	cout<<"|       Computer Science and Engineering          |"<<endl;
	cout<<"|   CSCE 1030 Section 002 - Computer Science I    |"<<endl;
	cout<<"|    Joshua Erwin 11209613 jpe0049@my.unt.edu     |"<<endl;
	cout<<"+-------------------------------------------------+"<<endl<<endl;

	int choice = 0;
	int enteredID = 0;
	do
	{	
		cout<< 	"1.Add\n"<< 
				"2.Remove\n"<<
				"3.Display\n"<< 
				"4.Search\n"<< 
				"5.Results\n"<< 
				"6.Quit\n"<< 
				"Enter choice: ";  
		cin >> choice;
		
		Operation my_operation;
		my_operation = static_cast<Operation>(choice);

		switch(my_operation)
		{
			case Add:
			cout<<"This is add function"<<endl;
			add_Student();
			break;
			
			case Remove:
			cout<<"This is remove function"<<endl;
			cout<<"Enter the ID of the student you want to remove: "; cin >> enteredID;
			remove_Student(enteredID);
			break;
			
			case Display:
			cout<<"This is display function"<<endl;
			display();
			break;
			
			case Search:
			cout<<"This is search function"<<endl;
			cout<<"Enter the ID of the student you want to search: "; cin >> enteredID;
			search(enteredID);
			break;
			
			case Results:
			cout<<"This is result function"<<endl;
			break;
			
			case Quit:
			cout<<"Goodbye."<<endl;
			exit(1);
			break;
			
			default:
			cout <<"That is not an option. Please try again."<<endl;
			break;
		}

	}while (choice!=6);

	return 0;
}

/*
struct Student{
string name;
int id;
int numTest;
int* testScores;
float averageTest;
};
*/


void add_Student()
{
	Student temp;
	ofstream fout;
	string fname;
	string lname;
	
    fout.open("student.dat", std::ios_base::app);
    if(fout.fail())
    {
	cout<<"Could not open file"<<endl;
	exit(1);
    }
    
	cout<< "Enter the last name of the student: "; 
	cin>>lname;
	
    cout<< "Enter the first name of the student: "; 
	cin.ignore();
	getline(cin,fname);
	
	temp.name = lname +","+fname;
	
	cout<< "Enter student ID: ";
	cin>> temp.id;
	
	cout<< "How many tests did this student take? ";
	cin>> temp.numTest;
	
	temp.testScores = new int[temp.numTest];
	for(int i = 0;i < temp.numTest ;i++)
	{
		cout<< "Enter test #"<< i+1<<":"; cin>> temp.testScores[i];
	}
	
	fout<<endl;
	fout<<temp.name<<",";
	fout<<temp.id<<",";
	fout<<temp.numTest<<",";
	for(int i = 0;i < temp.numTest ;i++)
	{
		fout<<temp.testScores[i]<<",";
	}
	
	fout.close();
	
	delete [] temp.testScores;
}

/*
struct Student{
string name;
int id;
int numTest;
int* testScores;
float averageTest;
};
*/


void remove_Student(int idRemove)
{
	ifstream fin;
	
    fin.open("student.dat");
    if(fin.fail())
    {
	cout<<"Could not read the file."<<endl;
	exit(1);
    }
	
	int studentNum = getNumber();
	Student* stu;
	stu = new Student[studentNum];
	
	bool match = false;
	string fname;
	string lname;
	string tempNum;
	int matchNum;
	for(int i = 0;i < studentNum ;i++)
	{
		getline(fin,lname,',');
		getline(fin,fname,',');
		stu[i].name = lname +","+fname;
		getline(fin,tempNum,',');
		stu[i].id = stoi(tempNum);
		if(stu[i].id==idRemove)
		{
			matchNum = i;
			match = true;
		}
		getline(fin,tempNum,',');
		stu[i].numTest = stoi(tempNum);
		
		stu[i].testScores = new int[stu[i].numTest];
		for(int j = 0;j < stu[i].numTest ;j++)
		{
			getline(fin,tempNum,',');
			stu[i].testScores[j] = stoi(tempNum);
		}
		fin.ignore();
	}
	
	if(match)
	{
		ofstream fout;
		
		fout.open("student.dat");
		if(fout.fail())
		{
		cout<<"Could not open file"<<endl;
		exit(1);
		}
		
		for(int i = 0;i < studentNum ;i++)
		{
			if(i==matchNum)
			{
				break;
			}
			fout<<stu[i].name<<",";
			fout<<stu[i].id<<",";
			fout<<stu[i].numTest<<",";
			for(int j = 0;j < stu[i].numTest ;j++)
			{
				fout<<stu[i].testScores[j]<<",";
			}
			if(i<(studentNum-2))
			{
				fout<<endl;	
			}
		}
		fout.close();
	}
	else
	{
		cout<<"Student not found."<<endl;
	}
	
	for(int i = 0;i < studentNum;i++)
	{
		delete [] stu[i].testScores;
	}
	delete [] stu;
	fin.close();	
	
}


void display()
{
	ifstream fin;
	
    fin.open("student.dat");
    if(fin.fail())
    {
	cout<<"Could not read the file."<<endl;
	exit(1);
    }
	
	int studentNum = getNumber();
	Student* stu;
	stu = new Student[studentNum];
	
	string fname;
	string lname;
	string tempNum;
	for(int i = 0;i < studentNum ;i++)
	{
		getline(fin,lname,',');
		getline(fin,fname,',');
		stu[i].name = lname +","+fname;
		getline(fin,tempNum,',');
		stu[i].id = stoi(tempNum);
		getline(fin,tempNum,',');
		stu[i].numTest = stoi(tempNum);
		
		stu[i].testScores = new int[stu[i].numTest];
		for(int j = 0;j < stu[i].numTest ;j++)
		{
			getline(fin,tempNum,',');
			stu[i].testScores[j] = stoi(tempNum);
		}
		fin.ignore();
	}
	
	for(int i = 0;i < studentNum ;i++)
	{
		cout<< setfill(' ')<< setw(30) <<stu[i].name;
		cout<< setfill(' ')<< setw(15) <<stu[i].id; 
		
		for(int j = 0;j < stu[i].numTest ;j++)
		{
			cout<< setfill(' ')<<setw(5) <<stu[i].testScores[j];
		}
		cout<<endl;
	}
	
	for(int i = 0;i < studentNum;i++)
	{
		delete [] stu[i].testScores;
	}
	delete [] stu;
	fin.close();	
}


void search(int idFind)
{
	ifstream fin;
	
    fin.open("student.dat");
    if(fin.fail())
    {
	cout<<"Could not read the file."<<endl;
	exit(1);
    }
	
	bool match = false;
	string fname;
	string lname;
	string tempNum;
	
	Student* stu;
	stu = new Student;
	int studentNum = getNumber();
	
	for(int i = 0;i < studentNum ;i++)
	{
		getline(fin,lname,',');
		getline(fin,fname,',');
		stu->name = lname +","+fname;
		getline(fin,tempNum,',');
		stu->id = stoi(tempNum);
		if(stu->id==idFind)
		{
			match = true;
		}
		
		getline(fin,tempNum,',');
		stu->numTest = stoi(tempNum);
		
		stu->testScores = new int[stu->numTest];
		for(int j = 0;j < stu->numTest ;j++)
		{
			getline(fin,tempNum,',');
			stu->testScores[j] = stoi(tempNum);
		}
		fin.ignore();
		
		if(match)
		{
			cout<< setfill(' ')<< setw(30) <<stu->name;
			cout<< setfill(' ')<< setw(15) <<stu->id; 
		
			for(int j = 0;j < stu->numTest ;j++)
			{
				cout<< setfill(' ')<<setw(5) <<stu->testScores[j];
			}
		cout<<endl;
		break;
		}
		
	}
	
	if(!match)
	{
		cout<<"Student not found."<<endl;
	}
	
	delete [] stu->testScores;
	delete stu;
	fin.close();	
}
