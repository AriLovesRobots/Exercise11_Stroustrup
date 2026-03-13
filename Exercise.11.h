#include "std_lib_facilities.h" 
 enum Month{
            january = 1 , february, march, april, may, june, july, august, september, october, november, december
         };

enum Day{
            Sunday = 1, Monday, Tuesday, Wednesday, Thursday, Friday, Saturday = 0
         };

class Date{

     private:

         int d;
         Month m;
         int y;

     public:

         
         

        Date(int d, Month m, int y);  //Constructor for checking and initialisation
        Date();                     //Default Constructor            
          
        class Bad_area{};
      
        const int day(){  return d;  } 
        const Month month(){  return m;  }   
        const int year(){  return y;  }
        void increment_year(){ y++; }

        void add_days(int n);
        bool is_leap_year();
        void add_month();
        
        
         
};

Date::Date(int dd, Month mm, int yy)
  :d(dd), m(mm), y(yy){}



Month operator++(Month& mm);


ostream& operator<<(ostream& os, Date& today);

Day day_of_week(Date& a);

Date next_workday(Date& a);




