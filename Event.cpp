/**
*Event.cpp:
*Implementation file for the Event class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/




#include "Event.h"



//camelCased name for all 3 integers - shaheer
//changed EIN to eventNumber - shaheer
//migrated code (constructor & parameterized constructor) that was in EventManager class to be here - shaheer
//migrated getters from EventManager class - shaheer


using namespace std;


Event::Event() { //Constructor for the class; initializes - shaheer
   string eventName = " ";
   string eventType = " ";
   string eventStatus = " ";
   string eventDate = " ";
   string location = " ";
   int standardPrice = 0;
   int eventCapacity = 0;
   int eventNumber = 0; // Event identification number
}
Event::Event(string a, string b, string c, string d, string e, string ST, int f, int g, int h) { //Parameterized constructor for the class - shaheer
   eventName = a;
   eventType = b;
   eventStatus = c;
   location = d;
   eventDate= e;
   eventStartTime = ST;
   standardPrice= f;
   eventCapacity= g;
   eventNumber= h;
}
/**Function GetEventName begins with program execution
*@return private string attribute eventName
*/
string Event::GetEventName() {return eventName;}
/**Function GetEventType begins with program execution
*@return private string attribute eventType
*/
string Event::GetEventType() {return eventType;}
/**Function GetEventStatus begins with program execution
*@return private string attribute eventStatus
*/
string Event::GetEventStatus() {return eventStatus;}
/**Function GetEventLocation begins with program execution
*@return private string attribute location
*/
string Event::GetEventLocation() {return location;}
/**Function GetEventDate begins with program execution
*@return private string attribute eventData
*/
string Event::GetEventDate() {return eventDate;}
/**Function GetEventPrice begins with program execution
*@return private integer attribute standardPrice
*/
int Event::GetEventPrice() {return standardPrice;}
/**Function GetEventCapacity begins with program execution
*@return private integer attribute eventCapacity
*/
int Event::GetEventCapacity() {return eventCapacity;}
/**Function GetEventNumber begins with program execution
*@return private integer attribute eventNumber
*/
int Event::GetEventNumber() {return eventNumber;}


