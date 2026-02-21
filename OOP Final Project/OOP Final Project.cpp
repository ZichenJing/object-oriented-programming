/*-------------------------------------------------------*/
/*Name: Zichen Jing (Nancy), NetID: zj2256 */
/*          Date: March 3, 2025           */
/*           OOP Final Project           */
/*--------------------------------------*/

/*------------------------START--------------------------*/

#include <iostream>
#include <iomanip>
#include <cmath>
#include <exception>
#include <ctime>
#include <string>

using namespace std;

//forward declaration of the Restaurant class
class Restaurant;

//Position class for x, y coordinates
class Position {
//variables are protected to facilitate inheritance
protected:
    double xcoordinate;
    double ycoordinate;
public:
    //default constructor initializing position to (0,0)
    Position(){
        xcoordinate=0;
        ycoordinate=0;
    }
    //non-default constructor
    Position(double x, double y){
        xcoordinate=x;
        ycoordinate=y;
    }
    //getters
    inline double getX() const {
        return xcoordinate;
    }
    inline double getY() const {
        return ycoordinate;
    }
    //setters
    void setX(double x){
        xcoordinate = x;
    }
    void setY(double y){
        ycoordinate = y;
    }
};

//Rider class representing delivery riders, inherit from Position class
class Rider : public Position {
private:
    int ID; //rider ID
    int priority; //rider priority
    static int numOfRiders; //counter for total number of riders
    Restaurant* restaurant; //reference to associated restaurant
    friend class Restaurant; //Restaurant class can access the above private members of Rider class
public:
    //default constructor, only needs the associated restaurant
    //use Position class for the coordinates
    Rider(Restaurant* restaurant): Position(){
        priority=3;
        numOfRiders++; //keep track of the number of riders
        ID=numOfRiders; //the sequence of creation will correspond to their ID thus each ID is unique
        this->restaurant=restaurant;
    }
    //non-default constructor
    //use Position class for the coordinates
    Rider(int x, int y, int p, Restaurant* restaurant): Position(x,y){
        priority=p;
        numOfRiders++;
        ID = numOfRiders;
        this->restaurant=restaurant;
    }
    //getters
    inline int getID() const {
        return ID;
    }
    inline int getPriority() const {
        return priority;
    }
    inline int getNumOfRiders() const {
        return numOfRiders;
    }
    //setter
    void setPriority(int p) {
        priority = p;
    }
    //function to move rider to a random position, and re-assign a random priority
     void move() {
        xcoordinate = rand_pos();
        ycoordinate = rand_pos();
        priority=rand_priority();
    }
    //overloading move function to move rider to a specific position, and re-assign a specific priority
    void move(double x, double y, int p) {
        xcoordinate=x;
        ycoordinate=y;
        priority=p;
    }
    //generate a random number between -100 to 100 to use for x, y coordinates
    double rand_pos() const {
        return double(rand() % 201 - 100);
    }
    //generate a random number between 1 and 3 to use for priority
    int rand_priority() const {
        return rand() % 3 + 1;
    }
    //display rider information
    void print() const {
        cout << left << setw(10) << ID << left << setw(13) << priority << "(" << left << xcoordinate << "," << left << ycoordinate << ")" << endl;
    }
};
//initialize static member numOfRiders of Rider class
int Rider::numOfRiders = 0;

//Order class representing an order made by a customer, inherit from Position class
class Order: public Position {
private:
    int OID; //order ID
    int priority; //order priority
    static int numOfOrders; //counter for total number of orders
    Restaurant* restaurant; //reference to associated restaurant
    string CustomOrder; //detail of the customer order
    friend class Restaurant; //Restaurant class can access the above private members of Order class
public:
    //default constructor, only needs the associated restaurant
    //use Position class for the coordinates
    Order(Restaurant* restaurant): Position(){
        priority = 3;
        CustomOrder="/";
        numOfOrders++; //keep track of the number of orders
        OID = numOfOrders; //the sequence of creation will correspond to their ID thus each ID is unique
        this->restaurant=restaurant;
    }
    //non-default constructor
    //use Position class for the coordinates
    Order(int x, int y, int p, string o, Restaurant* restaurant): Position(x,y) {
        priority = p;
        CustomOrder=o;
        numOfOrders++;
        OID = numOfOrders;
        this->restaurant=restaurant;
    }
    //getters
    inline int getOID() const {
        return OID;
    }
    inline int getPriority() const {
        return priority;
    }
    inline int getNumOfOrders() const {
        return numOfOrders;
    }
    inline string getCustomOrder() const {
        return CustomOrder;
    }
    //setters
    void setPriority(int p) {
        priority = p;
    }
    void setCustomOrder (string o) {
        CustomOrder=o;
    }
    //display order information
    void print() const {
        cout << left << setw(10) << OID << left << setw(13) << priority << left <<"(" << left << xcoordinate << left << "," << left << ycoordinate << left <<setw(10)<< ")" << left << setw(13) << CustomOrder<<endl;
    }
};
//initialize static member numOfOrders of Order class
int Order::numOfOrders = 0;

//Restaurant class representing the restaurant, inherit from Position class
class Restaurant: public Position {
private:
    int ID; //restaurant ID
    Rider ** riders; //array of riders for this restaurant
    int numOfRiders; //number of riders available in this restaurant
    Order ** orders; //array of orders for this restaurant
    int numOfOrders; //number of existing orders in this restaurant
    static int numOfRestaurants; //number of restaurants
    
public:
    //default constructor
    //use Position class for the coordinates
    Restaurant(): Position(){
        numOfRiders = 0;
        numOfOrders = 0;
        numOfRestaurants++; //keep track of the number of restaurants
        ID = numOfRestaurants; //the sequence of creation will correspond to their ID thus each ID is unique
    }
    //non-default constructor
    //use Position class for the coordinates
    Restaurant(double x, double y): Position(x,y){
        numOfRiders = 0;
        numOfOrders = 0;
        numOfRestaurants++;
        ID = numOfRestaurants;
    }
    //getters
    inline int getID() const  {
        return ID;
    }
    inline int getNumOfRiders() const {
        return numOfRiders;
    }
    inline int getNumOfOrders() const  {
        return numOfOrders;
    }
    inline int getNumOfRestaurants() const {
        return numOfRestaurants;
    }
    //calculate the distance between the restaurant and all riders
    double * Riderdist() const {
        double * distance = new double[numOfRiders];
        //go through the rider array
        for (int i = 0; i < numOfRiders; i++){
            //get the position of each rider, since Restaurant is friend class with Rider class, can access variables directly
            double x1 = riders[i]->xcoordinate;
            double y1 = riders[i]->ycoordinate;
            //get the position of the restaurant
            double x2 = xcoordinate;
            double y2 = ycoordinate;
            //calculate the distance
            distance[i] = sqrt((pow(x1 - x2, 2)) + (pow(y1 - y2, 2)));
        }
        return distance;
    }
    //update riders' positions and priorities
    void update(){
        for (int i = 0; i < numOfRiders; i++){
           riders[i]->move();
        }
    }
    //assign a rider to an order
    void assign(Order * O1){
        double * dist = Riderdist();
        int ctr(0);
        int * priorityArr = new int[numOfRiders];
        //check available riders based on priority
        for (int i = 0; i < numOfRiders; i++){
            if (riders[i]->priority <= O1->priority){
                priorityArr[ctr] = i;
                ctr++;
            }
        }
        //if no rider is available according to priority, show an error message and exit
        if (ctr == 0){
            delete[] priorityArr;
            delete[] dist;
            cout << "Sorry, no rider available for this order. Please try later!" << endl;
            return;
        }
        //otherwise, find the nearest rider with a matching priority
        int min =priorityArr[0];
        for (int i = 0; i < ctr; i++){
            int index = priorityArr[i];
            if (dist[index] < dist[min])
                min = index;
        }
        //move the nearest rider to the restaurant to pick up food
        riders[min]->xcoordinate=getX();
        riders[min]->ycoordinate=getY();
        //display information about the order and the assigned rider
        cout << "Order Information:" << endl;
        cout << "Order with ID " << O1->OID<< " placed at " << "(" << O1->xcoordinate<< "," << O1->ycoordinate<< "), has the priority level of " << O1->priority<< ". "<<"Order content: "<<O1->CustomOrder<<endl; //direct access to variables in Order class due to friendship
        cout << "Rider with ID " << riders[min]->ID<< " with priority " << riders[min]->priority << " has been assigned to this order."<<endl; //direct access to variables in Rider class due to friendship
        cout << "Distance from rider to the restaurant: " << dist[min] << endl;
        cout<< "Distance from the restaurant to the customer: " << sqrt(pow(O1->xcoordinate - getX(), 2) + pow(O1->ycoordinate- getY(), 2))<<endl;
        cout<<"Please wait while the rider gets your food and prepare cash or card to pay to the rider."<<endl;
        cout<<"\n";
        //move the rider that picked up food from the restaurant to the customer's location
        riders[min]->xcoordinate=O1->xcoordinate;
        riders[min]->ycoordinate=O1->ycoordinate;
        DeleteRider(min); //delete the rider from the restaurant rider list to indicate the rider as occupied
        //deallocation of memory
        delete[] priorityArr;
        delete[] dist;
    }
    //print available riders and orders for this restaurant
    void print() const {
        cout << "Restaurant with ID " << getID() << ":" << endl;
        cout<<"Available Riders:" << endl;
        cout << "Number of available riders: " << numOfRiders << endl;
        cout << left << setw(10) << "ID" << left << setw(10) << "Priority" << left << setw(10) << "Location" << endl;
        //go through each rider
        for (int i = 0; i < numOfRiders; i++){
            riders[i]->print();
        }
        cout << "\n"<<endl;
        cout<<"Existing Orders:" << endl;
        cout << "Number of orders: " << numOfOrders << endl;
        cout << left << setw(10) << "ID" << left << setw(13) << "Priority" << left << setw(13) << "Location" << left<<setw(13)<<"Order Info" <<endl;
        //go through each order
        for (int i = 0; i < numOfOrders; i++){
            orders[i]->print();
        }
        cout<<"\n";
    }
    //add a rider to the restaurant
    void Add(Rider * rider){
        Rider ** newRiders = new Rider * [numOfRiders + 1];
        for (int i = 0; i < numOfRiders; i++){
            newRiders[i] = riders[i];
        }
        newRiders[numOfRiders] = rider;
        riders = newRiders;
        numOfRiders++;
        update(); //randomize rider position and priority
    }
    //add an order to the restaurant
    void Add(Order * order){
        Order ** newOrders = new Order * [numOfOrders + 1];
        for (int i = 0; i < numOfOrders; i++){
            newOrders[i] = orders[i];
        }
        newOrders[numOfOrders] = order;
        orders = newOrders;
        numOfOrders++;
        update(); //randomize rider position and priority
        assign(order); //assign the order to available rider
    }
    //delete a rider from the restaurant (after being assigned an order to indicate the rider as occupied)
    void DeleteRider(int index){
        Rider ** newRiders = new Rider * [numOfRiders - 1];
        //skip the rider at [index] which is assgined to an order and copy the remaining riders
        for (int i = 0; i < index; i++){
            newRiders[i] = riders[i];
        }
        for (int i = index; i < numOfRiders - 1; i++){
            newRiders[i] = riders[i + 1];
        }
        riders = newRiders;
        numOfRiders--;
    }
    //destructor to delete dynamically allocated memory
    ~Restaurant(){
        for (int i = 0; i < numOfRiders; i++){
            delete riders[i];
        }
        delete[] riders;
        for (int i = 0; i < numOfOrders; i++){
            delete orders[i];
        }
        delete[] orders;
    }
};
//initialize static member numOfRestaurants of Restaurant class
int Restaurant::numOfRestaurants = 0;

//template function to validate user input, T is the datatype for the input
template <typename T>
//the inputs need to be consistent as one datatype
//to call the function, need to pass through reference the variable that will store the user input, the minimum valid value for the input, and the maximum valid value for the input
void validateInput(T &input, T minValue, T maxValue) {
    //exit only when the user make a valid input
    while (true) {
        try {
            cin >> input; //try to read the user input into the input variable which is passed to this function by reference
            //check if the user input is valid (type check)
            if (cin.fail()) {
                throw invalid_argument("Invalid input: Please enter a valid numerical value.");
            }
            //check if input is within the specified range
            if (input < minValue || input > maxValue) {
                throw out_of_range("Invalid input: Value must be within the specified range.");
            }
            //if no exceptions were thrown, break out of the loop, the user has made a valid input
            break;
        } catch (const invalid_argument& e) {
            //catch invalid input (non-numeric values)
            cout << e.what() << endl;
            cin.clear(); //clear the error state of the cin stream
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); //ignore the rest of the input line until the end of the line signaled by \n (newline character)
        } catch (const out_of_range& e) {
            //catch out of range values
            cout << e.what() << endl;
        }
    }
}

int main(){
    srand((unsigned)time(NULL)); //set the seed for the random number generator
    int rider, priority;
    int choice=0;
    string CustomOrder;
    double xcoordinate, ycoordinate;
    //create a restaurant at coordinates (0,0)
    Restaurant *Res=new Restaurant (0.0, 0.0);
    rider=5; //declare a local variable to initialize 5 riders
    //loop to create riders properly using the Rider class
    for(int i=0; i<rider; i++){
        Rider *R1=new Rider(Res); //create a new rider object for the restaurant
        Res->Add(R1); //add the rider to the restaurant's rider list
    }
    //display a menu to prompt user input
    do{
        cout<<"Thank you for visiting Zhong Hua Chinese Restaurant"<<endl;
        cout<<"Please choose what you want to do :"<<endl;
        cout<<"1. Make an order"<<endl;
        cout<<"2. Check the riders and orders status of the restaurant"<<endl;
        cout<<"3. Exit"<<endl;
        //validate user input for choice, must be 1, 2, or 3
        validateInput(choice, 1, 3);
        switch (choice){
            //case 1 is to make an order
            case 1: {
                cout<<"Please type in what you want to order"<<endl;
                cin.ignore();
                getline(cin, CustomOrder); //take the full order description
                cout<<"\n"<<endl; //empty line for better display
                cout << "Thank you for the order, please provide your x-coordinate location within the range of -100 to 100"<<endl;
                //validate user input for x coordinate, must be within -100 to 100
                validateInput(xcoordinate, -100.0, 100.0);
                cout << "Please provide your y-coordinate location within the range of -100 to 100"<<endl;
                //validate user input for y coordinate, must be within -100 to 100
                validateInput(ycoordinate, -100.0, 100.0);
                cout<<"\n"<<endl;
                cout<<"We offer three delivery mode, please choose the one you prefer:"<<endl;
                cout<<"Enter 1 for Gold (+$10)"<<endl;
                cout<<"Enter 2 for Silver (+$5)"<<endl;
                cout<<"Enter 3 for Standard (+$0)"<<endl;
                //validate user input for priority, must be 1, 2, or 3
                validateInput(priority, 1, 3);
                //create a new order object with user provided coordinates, priority, and order description
                Order*O1=new Order(xcoordinate, ycoordinate, priority, CustomOrder, Res);
                Res->Add(O1); //add the order to the restaurant's order list
                //check if the number of orders exceeds the number of riders
                if(Res->getNumOfOrders()>Res->getNumOfRiders()){
                    //create 5 new riders whenever the number of order is larger than number of rider, to accommodate different priorities
                    for(int i=0; i<5; i++){
                        Rider *R1=new Rider(Res);
                        Res->Add(R1);
                    }
                }
                break;
            }
            //case 2 is to get the information of riders and orders belonging to the restaurant
            case 2: {
                Res->print();
                break;
            }
            //case 3 is to exit the program
            case 3: {
                cout<<"\n"<<endl;
                cout<<"Thank you for using the program, goodbye!"<<endl;
                exit(1); //exit the program with return code 1
            }
        }
    } while (choice!=3); //continue looping until the user selects 3
    
    return 0;
}
