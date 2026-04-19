#include <iostream>
#include <string>
using namespace std;

// Unambiguous Door States
enum class Door
{
  SAFE_EXIT,
  TRAP,
  STARTING_POINT
};

// Security System Class
class SecuritySystem
{
private:
  int generatedID;
  bool isAuthorized;

public:
  /**
   * STAGE 1: CREDENTIAL VERIFICATION
   * credentials are evaluated by the system and a passScore is calculated out of 100.
   * Generates a "Status Token" (generatedID) that acts a token for dynamic access of doors, based on credential quality as manual verification via each credential check for door opening logic becomes complex and time-consuming.
   */
  void submitCredentials(int passScore)
  {
    if (passScore >= 90)
    {
      generatedID = 100; // Even: All credentials passed Successfully
      std::cout << "[System] All credentials verified. ID 100 generated.\n";
    }
    else if (passScore >= 50)
    {
      generatedID = 25; // Odd, Divisible by 5: Partial credentials Passed
      std::cout << "[System] Partial credentials detected. ID 25 generated.\n";
    }
    else
    {
      generatedID = 13; // Odd, Non-divisible by 5: All credentails failed
      std::cout << "[System] All credentials failed. ID 13 generated.\n";
    }
  }

  /**
   * STAGE 2: DOOR LOGIC(for opening doors based on generated ID)
   * Decides which door should be chosen based on the generated ID.
   */
  Door chooseDoor()
  {
    if (generatedID % 2 == 0)
    {
      return Door::SAFE_EXIT; // Even ID: Safe Exit
    }
    else if (generatedID % 5 == 0)
    {
      return Door::STARTING_POINT; // Odd and Divisible by 5: Back to Starting Point for Review
    }
    else
    {
      return Door::TRAP; // Odd and Non-divisible by 5: Trap Door
    }
  }

  /**
   * STAGE 3: AUTHORITY REVIEW
   * Handles the "Back to Starting Point" case.
   * For Unautherised Access (Back to Starting Point), the system allows for a review of credentials by an authority figure.
   * If successful, the ID is incremented to an even number (Safe Exit). If unsuccessful, the ID is changed to a trap-triggering odd number, leading to the Trap Door.
   */
  void reviewDetails(bool authorityApproval)
  {
    if (chooseDoor() == Door::STARTING_POINT)
    {
      std::cout << "[Guard] Reviewing details for ID " << generatedID << "...\n";
      if (authorityApproval)
      {
        std::cout << "[Guard] Review Successful. Upgrading access...\n";
        generatedID++; // Increment generatedID to an Even value (Safe Exit)
      }
      else
      {
        std::cout << "[Guard] Review Failed. Moving to Trap state.\n";
        generatedID = 7; // Change to a Trap-triggering ID leading to the Trap Door
      }
    }
  }

  // Executes the action based on the chosen door
  void executeDoorAction()
  {
    Door target = chooseDoor();
    switch (target)
    {
    case Door::SAFE_EXIT:
      std::cout << ">> ACTION: SAFE EXIT DOOR OPENED.\n";
      break; // Opening the safe exit door
    case Door::STARTING_POINT:
      std::cout << ">> ACTION: RETURNING TO STARTING POINT FOR REVIEW.\n";
      break; // Opening the door that leads back to the starting point for review
    case Door::TRAP:
      std::cout << ">> ACTION: TRAP DOOR OPENED.\n";
      break; // Opening the trap door
    }
  }
};

// Main function to demonstrate the security system
int main()
{
  SecuritySystem facility;

  std::cout << "--- TEST CASE: VISITOR WITH PARTIAL CREDENTIALS ---\n";
  facility.submitCredentials(65); // Partial pass
  facility.executeDoorAction();   // Redirected to start

  facility.reviewDetails(true); // Authority approves
  facility.executeDoorAction(); // Now Safe Exit opens!

  std::cout << "\n--- TEST CASE: INTRUDER ---\n";
  facility.submitCredentials(10); // Fail
  facility.executeDoorAction();   // Immediate Trap

  return 0;
}