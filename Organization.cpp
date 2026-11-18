
#include "Organization.h"
using namespace std;

Organization::Organization() { //default constructor
    OrganizationName = "";
    OrganizationMax = 0;
}
Organization::Organization(string name, int maxCap) { //
    OrganizationName = name;
    OrganizationMax = maxCap;
}
void Organization::CreateOrg(string Name, int Max) {
    cout<<"Enter the name of the Organization: "<<endl;
    getline(cin>>ws, OrganizationName); //creates the name including whitespace
    cout<<"Enter the max capacity of the event: "<<endl;
    cin>>OrganizationMax; //Max capacity for the organization
}
void Organization::DeleteOrg() {
    cout<<"Enter the name of the Organization organization: "<<endl;
}
string Organization::getOrganizationName() {
    return OrganizationName;
}
int Organization::getOrganizationMax() {
    return OrganizationMax;
}
void Organization::DisplayOrg() {
    cout << "  Name:     " << OrganizationName << endl;
    cout << "  Capacity: " << OrganizationMax << endl;
}
