#include "Exercise.11.h"
#include "std_lib_facilities.h"



//this function adds n days to the class d value; it's useful for finding the next workday
//if we don't use this function, days won't roll over!

//Date Date::next_workday(){ }

void Date:: add_days(int n){
      
     bool flag31 = false;
     bool flag30 = false;
     bool flag_feb = false;
     

     //checking all months->what type of month it is and setting up a flag
     switch(m){
        case january: case march: case may: case july: case august: case october: case december:
              flag31 = true;
              break;
        case april: case september: case november:
              flag30 = true;
              break;
        case february:
              flag_feb = true;
              break;
        default:
               error("An error has happened finding the month in add_days()");
     }
     
            d =  (d+n);
            
            
            //checking up every flag and adding days accordingly!
            if (flag31 == true && d> 31) 
            { 
                 
                       d = d % 31;
                       add_month(); 

            }
            else if (flag30 == true && d> 30){
                 
                       d = d % 30;
                       add_month();                    
            }     
            else if (flag_feb == true){
                   if (is_leap_year() == true && d>29)
                   {
                           d = d % 29;
                           add_month();
                   }else if (is_leap_year() == false &&  d  > 28)
                           d = d % 28;
                           add_month(); 
            }

     
}

void Date::add_month(){

      if(m == december) {
            increment_year();
            m = january;
      }
      else { m = (Month)(m + 1);} 
}

bool Date::is_leap_year(){

    bool modulo4 = (y % 4) == 0; 
    bool modulo100 = (y % 100) == 0;
    bool modulo400 = (y % 400) == 0;
      
        if ((modulo4 && !modulo100 )|| modulo400) return 1;
        else return 0;
}

  
//Date::Month operator++(Date::Month& m){
     
//      switch(m){
//          case Month::jan: m = Month::feb; break;
//          case Month::feb: m = Month::mar; break;
//          case Month::mar: m = Month::apr; break;
//         case Month::apr: m = Month::may; break;
//         case Month::may: m = Month::jun; break;
//          case Month::jun: m = Month::jul; break;
//          case Month::jul: m = Month::aug; break; 
//          case Month::aug: m = Month::sep; break;
//          case Month::sep: m = Month::oct; break;
//          case Month::oct: m = Month::nov; break;
//          case Month::nov: m = Month::dec; break;
//          case Month::dec: m = Month::jan; break;
//      }
//      return m; 
//}

Day int_to_day(int d){
    Day dd; 
    switch(d){
       case 0: dd = Saturday; break;
       case 1: dd = Sunday; break;
       case 2: dd = Monday; break;
       case 3: dd = Tuesday; break;
       case 4: dd = Wednesday; break;
       case 5: dd = Thursday; break;
       case 6: dd = Friday; break;
       default: error("Problem converting int to day!"); break;
         
   }
   return dd; 
}
ostream& operator<<(ostream& os, Date& a){
      
      return os<<'('<<a.day()<<"/"<<a.month()<<"/"<<a.year()<<')'<<endl;
}



Day day_of_week(Date& a){
       
    int q = a.day();
    int m = a.month();
    int K = a.year() % 100;
    int J = a.year()/100;
    //applying Zeller's formula  
    int h =( q +  ( (13*(m + 1))/5 )  + K + K/4 + J/4 - 2*J)  % 7;
    
    h = (((h % 7)+7) % 7);  //this makes sure the result is always positive
    
    Day result = int_to_day(h);
    return result;

}

Date next_workday(Date& a){
      int dd, yy;
      Month mm; 
      
      
      switch(day_of_week(a)){

      case Friday:
            a.add_days(3);
            break;
      case Saturday:
            a.add_days(2);
            break;
      default:
            a.add_days(1);
            break;  
          
      }
           dd = a.day();
           mm = a.month();
           yy = a.year();
       
      Date b(dd, mm, yy);
      return b;     

}


int main(){
   try{
         Date today(20,april,2007);
         
         Date b = next_workday(today);  

           cout<<day_of_week(today)<<endl;
           cout<<b; 
         
 
   }catch(exception& e){
             
         cerr<<e.what();

   }catch(...){
         
          cerr<<"Oops! Exception unknown...";

   }   

}