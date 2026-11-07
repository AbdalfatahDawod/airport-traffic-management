/*
Name:Abdalfatah Dawoud
ID:1231540
Section:1
Dr.Ala Hashesh
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FLIGHTS_FILE "flight.txt"
#define PASSENGERS_FILE "passenger.txt"

typedef struct passenger *Passenger;
struct passenger
{
    char name[50];
    char passport[20];
    char flightID[20];
    Passenger next;
};

typedef struct flight *Flight;
struct flight
{
    char flightID[20];
    char state[20];
    char date[20];
    char time[10];
    Passenger passengers;
    Flight next;
};

typedef struct flightList *FlightList;
struct flightList
{
    Flight head;
    Flight last;

};

FlightList arrivalsList;
FlightList departuresList;
FlightList emergenciesList;
FlightList archiveList;

//Compare two date-time values
int compareTwoDateAndTime(char date1[], char time1[], char date2[], char time2[], int withminutes)
{

    int day1, month1, year1;//to store day-month-year
    int day2, month2, year2;
    int hour1, minute1;//to store hour - minuite
    int hour2, minute2;
    // split date and time to day-month-year-hour-minutes
    sscanf(date1, "%d-%d-%d", &day1, &month1, &year1);
    sscanf(date2, "%d-%d-%d", &day2, &month2, &year2);
    sscanf(time1, "%d:%d", &hour1, &minute1);
    sscanf(time2, "%d:%d", &hour2, &minute2);

    if (year1 != year2) return year1 - year2;//compare year
    if (month1 != month2) return month1 - month2;// compare months if year equal
    if (day1 != day2) return day1 - day2;//compare day if months equal
    if (hour1 != hour2) return hour1 - hour2;//compare hour if day equal

    if(withminutes)
    return minute1 - minute2; //return diffrence
    else
        return 0;
}

void creatFlightList(FlightList list)
{
    list->head = list->last = NULL;
}

int isListEmpty(FlightList list)
{
    return list->head == NULL;
}

void insertFlightSorted(FlightList list, Flight f)//insert new flight
{
    f->next = NULL;

    if (isListEmpty(list))//if empty then add at first
    {
        list->head = list->last = f;
        return;
    }
     // if new flight is earlier than head then insert at beginning
    if (compareTwoDateAndTime(f->date, f->time, list->head->date, list->head->time,1) < 0)
    {
        f->next = list->head;
        list->head = f;
        return;
    }
   // to insert for middle or last
    Flight prev = NULL;
    Flight curr = list->head;

   // Continue while new flight is later in time
    while (curr && compareTwoDateAndTime(f->date, f->time, curr->date, curr->time,1) >= 0)
    {
        prev = curr;
        curr = curr->next;
    }
    // insert between prev and curr
    prev->next = f;
    f->next = curr;

    if (curr == NULL)// if end
        list->last = f;//update last
}

// list is order then first in first out(FIFO)
Flight removeOldestFlight(FlightList list)
{
    // if list is empty then nothing remove
    if (isListEmpty(list))
        return NULL;

    Flight f = list->head; //Oldest flight is always at the head
    list->head = list->head->next;

   // if list become empty after remove
    if (list->head == NULL)
        list->last = NULL;//update the last

    f->next = NULL;
    return f; //return removed flight
}

Passenger createPassenger(char name[], char passport[], char flightID[])
{
    Passenger p = malloc(sizeof(struct passenger));
    strcpy(p->name, name);//copy name and store in p
    strcpy(p->passport, passport);//copy passport and store in p
    strcpy(p->flightID, flightID);//copy flight Id and store in p
    p->next = NULL;
    return p;
}

Flight createFlight(char id[], char state[], char date[], char time[])
{
    Flight f = malloc(sizeof(struct flight));
    strcpy(f->flightID, id);//copy flightID and store in f
    strcpy(f->state, state);//copy state and store in f
    strcpy(f->date, date);//copy date and store in f
    strcpy(f->time, time);//copy time and store in f
    f->passengers = NULL;
    f->next = NULL;
    return f;
}

int countPassengers(Flight f)
{
    int c = 0;
    Passenger p = f->passengers;//start at first passenger
    while (p)//if p!=Null (if still passenger)
    {
        c++;
        p = p->next;
    }
    return c;
}


Flight findFlightByID(char id[], FlightList *whichList, Flight *prevNode)
{
    FlightList lists[4] = { arrivalsList, departuresList, emergenciesList, archiveList };

    for (int i = 0; i < 4; i++) //search in all list
    {
        Flight prev = NULL;
        Flight curr = lists[i]->head;

        while (curr)//if not equal not
        {
            if (strcmp(curr->flightID, id) == 0)  // match found
            {
                if (whichList)
                    *whichList = lists[i];  // Return which list the flight was found in
                if (prevNode)
                 *prevNode = prev;  // Return previous node if caller needs it
                return curr;
            }
            curr = curr->next;
        }
    }
    return NULL;//not found
}

Flight removeFlightNode(FlightList list, Flight f, Flight prev)
{
    if (prev == NULL)//if first
        list->head = f->next;      // removing head
    else
        prev->next = f->next;      // removing middle

    if (f == list->last)
        list->last = prev;         // removing last

    f->next = NULL;                // detach node
    return f;
}

void addPassengerToFlight(Flight f, Passenger p)
{
    if (f->passengers == NULL) //if there are no passengers
        f->passengers = p;
    else
    {
        Passenger curr = f->passengers;
        while (curr->next)// go to last passengers
            curr = curr->next;
        curr->next = p; // add new passengers
    }
}

Passenger removePassengerFromFlight(Flight f, char passport[])
{
    Passenger prev = NULL;
    Passenger curr = f->passengers;

    while (curr)
    {
        if (strcmp(curr->passport, passport) == 0)  //match found
        {
            if (prev == NULL) // if first
                f->passengers = curr->next;
            else //if middle or last
                prev->next = curr->next;

            curr->next = NULL; // unlink
            return curr; // return passenger
        }
        prev = curr;
        curr = curr->next;
    }
    return NULL; //not found
}

void printPassengers(Flight f)
{
    printf("\n---------- All Passengers in flight %s --------\n",f->flightID);
    Passenger p = f->passengers;
    while (p)
    {
        printf("Name: %-10s  |    Passport: %-15s\n", p->name, p->passport);
        p = p->next;
    }
}

//check if there is the passport in the same flight
int isPassportExistsInFlight(Flight f, char passport[])
{
    Passenger p = f->passengers;
    while (p)
    {
        if (strcmp(p->passport, passport) == 0)
            return 1;//exist
        p = p->next;
    }
    return 0; // does not exist
}

//check if the flight is in archive (canclled or landed)
int isFlightInArchive(Flight f)
{
    Flight curr = archiveList->head;
    while (curr)
    {
        if (curr == f) //same
            return 1;
        curr = curr->next;
    }
    return 0;
}

void loadFlightsFromFile()
{
    FILE *fp = fopen(FLIGHTS_FILE, "r");
    if (!fp) return;

    char id[20], state[20], date[20], time[20];

   //skip header
    fscanf(fp, "%*[^\n]\n");

    // read from file and split and store in variables
    while (fscanf(fp, " %19[^;]; %19[^;]; %19[^;]; %19[^\n]\n",
                  id, state, date, time) == 4)
    {

        Flight f = createFlight(id, state, date, time);

         // insert into correct list
        if (strcmp(state, "Arrival") == 0) // if state is Arrival
            insertFlightSorted(arrivalsList, f);

        else if (strcmp(state, "Departure") == 0) // if state is Departure
            insertFlightSorted(departuresList, f);

        else if (strcmp(state, "Emergency") == 0)// if state is Emergency
            insertFlightSorted(emergenciesList, f);

        else
            insertFlightSorted(archiveList, f);// if state is cancelled or arrived
    }

    printf("Flights loaded successfully from %s\n", FLIGHTS_FILE);

    fclose(fp);
}

void loadPassengersFromFile()
{
    FILE *fp = fopen(PASSENGERS_FILE, "r");
    if (!fp) return;

    char name[50], passport[20], flightID[20];

    //skip header
    fscanf(fp, "%*[^\n]\n");

   // read from file and split and store in variables
    while (fscanf(fp, " %49[^;]; %19[^;]; %19[^\n]\n",
                  name, passport, flightID) == 3)
    {
         // find identical flight
        Flight f = findFlightByID(flightID, NULL, NULL);
        if (!f)
        {
            printf("Warning: passenger %s refers to unknown flight %s\n",
                   name, flightID);
            continue;
        }

      // create passenger node
        Passenger p = createPassenger(name, passport, flightID);

        addPassengerToFlight(f, p);
    }

    fclose(fp);
    printf("Passengers loaded successfully from %s\n", PASSENGERS_FILE);
}


void savePassengersToFile()
{
    FILE *fp = fopen(PASSENGERS_FILE, "w");
    if (!fp) return;

    fprintf(fp, "Name;Passport;FlightID\n");// write header

    FlightList lists[4] = { arrivalsList, departuresList, emergenciesList, archiveList };

    for (int i = 0; i < 4; i++)
    {
        Flight f = lists[i]->head;
        while (f) // loop through all flights in  list
        {
            Passenger p = f->passengers;
            while (p)// write each passenger in this flight
            {
                fprintf(fp, "%s;%s;%s\n", p->name, p->passport, f->flightID);
                p = p->next;
            }
            f = f->next;
        }
    }

    fclose(fp);
}

void saveFlightsToFile()
{
    FILE *fp = fopen(FLIGHTS_FILE, "w");
    if (!fp) return;

    fprintf(fp, "ID;State;Date;Time\n");//write header

    FlightList lists[4] = { arrivalsList, departuresList, emergenciesList, archiveList };

    for (int i = 0; i < 4; i++)
    {
        Flight curr = lists[i]->head;
         // write each flight in the  list
        while (curr)
        {
            fprintf(fp, "%s;%s;%s;%s\n",
                    curr->flightID, curr->state,
                    curr->date, curr->time);
            curr = curr->next;
        }
    }

    fclose(fp);
}

void addNewFlight()
{
    char id[20], type[20], date[20], time[20];
    int emergencyFlag = 0;

    printf("Enter flight ID: ");
    scanf("%s", id);

    Flight found = findFlightByID(id, NULL, NULL);
    if (found)// check if ID already exists in any list
    {
       printf("Error: A flight with ID %s already exists.\n", id);
        return;
    }

    printf("Enter Type\n1-Arrival\n2-Departure: ");
    int t;
    scanf("%d", &t);

    if (t == 1)
    {
        strcpy(type, "Arrival");
        printf("Is Emergency? Yes(1)/NO(0): ");
        scanf("%d", &emergencyFlag);
    }
    else
    {
        strcpy(type, "Departure");
    }
    // read date and time from user
     printf("Enter date (DD-MM-YYYY): ");
    scanf("%s", date);
    printf("Enter time (HH:MM): ");
    scanf("%s", time);


    if (emergencyFlag == 1)
    {
        Flight f = createFlight(id, "Emergency", date, time);
        insertFlightSorted(emergenciesList, f);
    }
    else // normal arrival or departure
    {
        Flight f = createFlight(id, type, date, time);

          // insert flight in the correct  list
        if (strcmp(type, "Arrival") == 0)
            insertFlightSorted(arrivalsList, f);
        else
            insertFlightSorted(departuresList, f);
    }
}

void landFlight()
{
    Flight f = NULL;

    int hasEmergency = !isListEmpty(emergenciesList); // check if emergency flights exist
    int hasArrival   = !isListEmpty(arrivalsList);    // check if arrival flights exist

    // no flights at all
    if (!hasEmergency && !hasArrival)
    {
        printf("No flights to land.\n");
        return;
    }

    // both emergency and arrival exist
    if (hasEmergency && hasArrival)
    {
        Flight e = emergenciesList->head;
        Flight a = arrivalsList->head;
        int sameDay = (compareTwoDateAndTime(e->date, "00:00", a->date, "00:00", 0) == 0);
        int sameHour = (compareTwoDateAndTime(e->date, e->time, a->date, a->time, 0) == 0);

        if (sameDay && sameHour)
        {
            f = removeOldestFlight(emergenciesList);
            strcpy(f->state, "Emergency landed");
            printf("Flight %s has landed (Emergency)\n", f->flightID);
        }
        else
        {
            // compare full date + full time using minutes
            int cmp = compareTwoDateAndTime(e->date, e->time, a->date, a->time, 1);

            if (cmp < 0)  // emergency is earlier
            {
                f = removeOldestFlight(emergenciesList);
                strcpy(f->state, "Emergency landed");
                printf("Flight %s has landed (Emergency)\n", f->flightID);
            }
            else          // arrival is earlier
            {
                f = removeOldestFlight(arrivalsList);
                strcpy(f->state, "Landed");
                printf("Flight %s has landed (Arrival)\n", f->flightID);
            }
        }
    }
    // only emergency exists
    else if (hasEmergency)
    {
        f = removeOldestFlight(emergenciesList);
        strcpy(f->state, "Emergency landed");
        printf("Flight %s has landed (Emergency)\n", f->flightID);
    }
    // only arrival exists
    else
    {
        f = removeOldestFlight(arrivalsList);
        strcpy(f->state, "Landed");
        printf("Flight %s has landed (Arrival)\n", f->flightID);
    }

    // add landed flight to archive list
    insertFlightSorted(archiveList, f);
}


void departFlight()
{
    if (isListEmpty(departuresList))// if departure list has no flights
    {
        printf("No flights.\n");
        return;
    }

    Flight f = removeOldestFlight(departuresList); // remove the first earliest departure flight
    strcpy(f->state, "Departed");
    insertFlightSorted(archiveList, f);
}

void cancelFlight()
{
    char id[20];
    printf("Enter ID: ");
    scanf("%s", id);

    FlightList L;
    Flight prev;
    Flight f = findFlightByID(id, &L, &prev);

    if (!f)
    {
        printf("Not found.\n");
        return;
    }

    removeFlightNode(L, f, prev);  // delete from correct list
    strcpy(f->state, "Cancelled");
    insertFlightSorted(archiveList, f);
}

void printOneFlight(Flight f, int withPassengers)
{
     // print basic flight information
    printf("Flight %-8s | %-9s | %-8s %-8s | Passengers: %-4d\n",
           f->flightID, f->state, f->date, f->time, countPassengers(f));
     //
    if (withPassengers)
        printPassengers(f);
}

void printList(char state[], FlightList list, int withPassengers)
{
    printf("======================= %8s =========================\n", state);

    if (isListEmpty(list))
    {
        printf("[Empty]\n");
        return;
    }

    Flight curr = list->head;
    while (curr)
    {
        printOneFlight(curr, withPassengers);
        curr = curr->next;
    }
}

void printAllFlights()
{
    printList("Arrivals", arrivalsList, 0);
    printList("Departures", departuresList, 0);
    printList("Emergencies", emergenciesList, 0);
}

void printFlightDetail()
{
    char id[20];
    printf("Enter ID: ");
    scanf("%s", id);

    Flight f = findFlightByID(id, NULL, NULL);

    if (!f)
    {
        printf("Not found.\n");
        return;
    }

    printOneFlight(f, 1);
}

void printFlightStatus()
{
    printList("Arrivals", arrivalsList, 0);
    printList("Departures", departuresList, 0);
    printList("Emergencies", emergenciesList, 0);
    printList("Archive", archiveList, 0);
}

void managePassengers()
{
    int choice;

    do
    {
        printf("\nPassenger Management:\n");
        printf("1. Print\n");
        printf("2. Add\n");
        printf("3. Remove\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        if (choice == 4) break;

        char flightID[20];
        printf("Enter flight ID: ");
        scanf("%s", flightID);

        Flight f = findFlightByID(flightID, NULL, NULL);
        if (!f) {
            printf("The flight with \"ID:%s\" does not exist\n",flightID);
            continue;
        }

        if (choice == 1)
        {
            printPassengers(f);
        }
        else if (choice == 2)
{
    char name[50], passport[20];

    //check if the flight is in archive (canclled or landed)
    if (isFlightInArchive(f))
    {
        printf("Error: Cannot add passengers to a flight in the archive.\n");
        continue;
    }
    printf("Name: ");
    scanf("%s", name);

    printf("Passport: ");
    scanf("%s", passport);


    //check if there is the passport in the same flight
    if (isPassportExistsInFlight(f, passport))
    {
        printf("Error: Passport %s already exists in this flight!\n", passport);
        continue;
    }

    Passenger p = createPassenger(name, passport, flightID);
    addPassengerToFlight(f, p);
    printf("Passenger added successfully.\n");
}

        else if (choice == 3)
        {
            char passport[20];
            printf("Passport to remove: ");
            scanf("%s", passport);
            Passenger p = removePassengerFromFlight(f, passport);
            if (p) free(p);
        }

    }
    while (choice != 4);
}

void printMenu()
{
    printf("\n====== Airport Traffic System ======\n");
    printf("1. Load data\n");
    printf("2. Print flights\n");
    printf("3. Flight details\n");
    printf("4. Add flight\n");
    printf("5. Land flight\n");
    printf("6. Depart flight\n");
    printf("7. Cancel flight\n");
    printf("8. Status\n");
    printf("9. Passengers\n");
    printf("10. Exit\n");
    printf("Choice: ");
}
void freePassengers(Passenger p)
{
    while (p)
    {
        Passenger tmp = p;
        p = p->next;
        free(tmp);
    }
}

void freeFlightList(FlightList list)
{
    Flight curr = list->head;
    while (curr)
    {
        // to free all flight
        Flight tmp = curr;
        curr = curr->next;

        freePassengers(tmp->passengers); // Free all passengers
        free(tmp);   // Free flight usnig tmp(pointer)
    }

    free(list); // Free the list itself
}

int main()
{
    int choice;

    arrivalsList = malloc(sizeof(struct flightList));
    departuresList = malloc(sizeof(struct flightList));
    emergenciesList = malloc(sizeof(struct flightList));
    archiveList = malloc(sizeof(struct flightList));

    creatFlightList(arrivalsList);
    creatFlightList(departuresList);
    creatFlightList(emergenciesList);
    creatFlightList(archiveList);

    do
    {
        printMenu();
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            loadFlightsFromFile();
            loadPassengersFromFile();
            break;
        case 2:
            printAllFlights();
            break;
        case 3:
            printFlightDetail();
            break;
        case 4:
            addNewFlight();
            break;
        case 5:
            landFlight();
            break;
        case 6:
            departFlight();
            break;
        case 7:
            cancelFlight();
            break;
        case 8:
            printFlightStatus();
            break;
        case 9:
            managePassengers();
            break;
        case 10:
            saveFlightsToFile();
            savePassengersToFile();
            printf("Exiting....\n");
            break;
        default:
            printf("Invalid.\n");
        }

    }
    while (choice != 10);

    freeFlightList(arrivalsList);
    freeFlightList(departuresList);
    freeFlightList(emergenciesList);
    freeFlightList(archiveList);

    return 0;
}
