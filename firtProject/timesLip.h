#pragma once
#pragma warning(disable : 4996)
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <fstream>
using namespace std;

struct clsDate
{
    short _Year;
    short _Month;
    short _Day;
};



namespace MyTimesLip {


    bool leapEear(int number) {

        return ((number % 400 == 0 && number % 100 != 0) || (number % 4) == 0);

    }

    short NumberOfDaysInAMonth(short Month, short Year)
    {
        if (Month < 1 || Month>12)
            return 0;
        int NumberOfDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

        return (Month == 2) ? (leapEear(Year) ? 29 : 28) : NumberOfDays[Month - 1];

    }

    short dayOfWeekOrder(short Year, short month, short day) {

    
    int a = (14 - month) / 12;

    int y = Year - a;

    int m = month + (12 * a) - 2;

    int d = (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;

    return d;

}
    short dayOfWeekOrder(clsDate Date) {

        return dayOfWeekOrder(Date._Year, Date._Month, Date._Day);

    }

    string dayName(short dayOfWeekOrder) {
    
   
    string DaysOfWeek[] = { "sunday","monday","tusday","wensday","thursday","friday","satrday" };

    return DaysOfWeek[dayOfWeekOrder];
    
}

    string monthName(short month) {


    string DaysOfWeek[] = { "Jan", "Feb", "Mar","Apr", "May", "Jun","Jul", "Aug", "Sep","Oct", "Nov", "Dec" };


    return DaysOfWeek[month];

}

    short NumberOfDaysInYear(short Year, short month, short day) {

        short result = 0;

        for (short i = 1; i <= month - 1; i++)
        {

            result += NumberOfDaysInAMonth(i, Year);

        }

        return result + day;
    }

    clsDate GetDateFromDayOrderInYear(short Days, clsDate Date)
    {

        short RemainingDays = NumberOfDaysInYear(Date._Year, Date._Month, Date._Day) + Days;
        short MonthDays = 0;
        Date._Month = 1;
        while (true)
        {
            MonthDays = NumberOfDaysInAMonth(Date._Month, Date._Year);

            if (RemainingDays > MonthDays)
            {
                RemainingDays -= MonthDays;
                Date._Month++;

                if (Date._Month > 12)
                {
                    Date._Year++;
                    Date._Month = 1;
                }
            }
            else
            {
                Date._Day = RemainingDays;
                break;
            }
        }
        return Date;
    }

    bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
    {
        return (Date1._Year < Date2._Year) ? true : ((Date1._Year == Date2._Year) ? (Date1._Month < Date2._Month ? true : (Date1._Month == Date2._Month ? Date1._Day < Date2._Day : false)) : false);

    }
    bool IsDate1EqualDate2(clsDate Date1, clsDate Date2)
    {


        return (Date1._Year == Date2._Year) ? ((Date1._Month == Date2._Month) ? ((Date1._Day == Date2._Day) ? true : false) : false) : false;

    }
    bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
    {

        return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));

    }

    
    string ReplaceWordInString(string S1, string StringToReplace, string sRepalceTo)

    {
        short pos = S1.find(StringToReplace);

        while (pos != std::string::npos)
        {
            S1 = S1.replace(pos, StringToReplace.length(), sRepalceTo);

            pos = S1.find(StringToReplace);
        }
        return S1;
    }

    string FormateDate(clsDate date, string dateFormat = "dd/mm/yyyy") {

        string FormatedDateString = "";

        FormatedDateString = ReplaceWordInString(dateFormat, "dd", to_string(date._Day));

        FormatedDateString = ReplaceWordInString(FormatedDateString, "mm", to_string(date._Month));

        FormatedDateString = ReplaceWordInString(FormatedDateString, "yyyy", to_string(date._Year));

        return FormatedDateString;
    }

    
    enum enDateCompare { Before = -1, Equal = 0, After = 1 };
    enDateCompare compareDates(clsDate Date1, clsDate Date2) {

        if (IsDate1EqualDate2(Date1, Date2))

            return enDateCompare::Equal;

        else if (IsDate1BeforeDate2(Date1, Date2) == enDateCompare::After)

            return enDateCompare::Before;

        else

            return enDateCompare::After;
    }

    
    bool IsDateInPeriod(stPeriod Period1, clsDate inputDate) {


        if (
            compareDates(inputDate, Period1.startPeriod) == enDateCompare::Before
            ||
            compareDates(inputDate, Period1.endPeriod) == enDateCompare::After
            )
        {
            return false;
        }
        else
        {
            return true;
        }

    }

    
    int periodLengthInDays(stPeriod Period1, bool IncludeEndDay = false)

    {

        return GetDifferenceInDays(Period1.startPeriod, Period1.endPeriod, IncludeEndDay);

    }

    
    int CountOverlapDays(stPeriod Period1, stPeriod Period2) {

        int period1Length = periodLengthInDays(Period1);

        int period2Length = periodLengthInDays(Period2);
        int overLapDays = 0;

        if (!IsOverlapPeriods(Period1, Period2))
            return 0;

        if (period1Length < period2Length)
        {
            while (IsDate1BeforeDate2(Period1.startPeriod, Period1.endPeriod))
            {

                if (IsDateInPeriod(Period2, Period1.startPeriod))
                    overLapDays++;

                Period1.startPeriod = IncreaseDateByOneDay(Period1.startPeriod);

            }
        }
        else
        {
            while (IsDate1BeforeDate2(Period2.startPeriod, Period2.endPeriod))
            {

                if (IsDateInPeriod(Period1, Period2.startPeriod))
                    overLapDays++;

                Period2.startPeriod = IncreaseDateByOneDay(Period2.startPeriod);

            }
        }


        return overLapDays;
    }

    
    struct stPeriod
    {
        clsDate startPeriod;
        clsDate endPeriod;

    };
    bool IsOverlapPeriods(stPeriod Period1, stPeriod Period2) {


        if (
            compareDates(Period2.endPeriod, Period1.startPeriod) == enDateCompare::Before
            ||
            compareDates(Period2.startPeriod, Period1.endPeriod) == enDateCompare::After
            )
        {
            return false;
        }
        else
        {
            return true;
        }

    }

    
    bool isValideDate(clsDate Date) {

        if (Date._Day < 1 || Date._Day >31)
            return false;

        if (Date._Month < 1 || Date._Day >12)
            return false;

        if (Date._Month == 2)
        {
            if (leapEear(Date._Year))
            {
                if (Date._Month > 29)
                {
                    return false;
                }

            }
            else
            {
                if (Date._Day > 28)
                    return false;
            }
        }

        short DaysInAMonth = NumberOfDaysInAMonth(Date._Month, Date._Year);

        if (DaysInAMonth < Date._Day)
            return false;


        return true;

        // return (Date.Day <= NumberOfDaysInAMonth(Date.Month, Date.Year) && Date.Day > 0) ? ((12 >= Date.Month && 0 < Date.Month) ? true : false) : false;


    }


    bool IsLastDayInMonth(clsDate Date)
    {
        return (Date._Day == NumberOfDaysInAMonth(Date._Month, Date._Year));

    }
    bool IsLastMonthInYear(short Month)
    {
        return (Month == 12);
    }

    void swapDate(clsDate &Date1, clsDate &Date2) {

    clsDate TempDate;
    TempDate._Year = Date1._Year;
    TempDate._Month = Date1._Month;
    TempDate._Day = Date1._Day;
    Date1._Year = Date2._Year;
    Date1._Month = Date2._Month;
    Date1._Day = Date2._Day;
    Date2._Year = TempDate._Year;
    Date2._Month = TempDate._Month;
    Date2._Day = TempDate._Day;
}
    int GetDifferenceInDays(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
   
{
    int Days = 0;

    if (!IsDate1BeforeDate2(Date1, Date2))
    {
        swapDate(Date1,Date2);
    }

    while (IsDate1BeforeDate2(Date1, Date2))
    {
        Days++;
        Date1 = IncreaseDateByOneDay(Date1);
    }
    return IncludeEndDay ? ++Days : Days;
}

   
    bool IsItEndOfWeekEnd(clsDate Date) {

        short DayIndex = dayOfWeekOrder(Date._Year, Date._Month, Date._Day);


        return (DayIndex == 6 || DayIndex == 5) ? true : false;
    }
    bool IsItBusinessDay(clsDate Date) {

        return !IsItEndOfWeekEnd(Date);
    }
    short CalculateVacationDays(clsDate DateFrom, clsDate DateTo) {

        short daysCounter = 0;

        while (IsDate1BeforeDate2(DateFrom, DateTo)) {

            if (IsItBusinessDay(DateFrom))
                daysCounter++;

            DateFrom = IncreaseDateByOneDay(DateFrom);
        }



        return daysCounter;
    }
    
    clsDate CalculateVacationReturnDate(clsDate DateFrom, short VacationDays) {

        short weekEndCounter = 0;

        while (IsItEndOfWeekEnd(DateFrom)) {

            DateFrom = IncreaseDateByOneDay(DateFrom);
        }

        for (short i = 1; i <= VacationDays + weekEndCounter; i++)
        {
            if (IsItEndOfWeekEnd(DateFrom))
                weekEndCounter++;

            DateFrom = IncreaseDateByOneDay(DateFrom);
        }

        //while الثانية مهمتها تنقل يوم العمل الى اول يوم فيه دوام اذا كانت الاجازة تنتهي في عطلة نهاية الاسبوع

        while (IsItEndOfWeekEnd(DateFrom)) {

            DateFrom = IncreaseDateByOneDay(DateFrom);
        }

        return DateFrom;

        /*short daysCounter = 0;

        while (daysCounter != VacationDays) {

            if (IsItBusinessDay(DateFrom))

                daysCounter++;

            DateFrom = IncreaseDateByOneDay(DateFrom);
        }

        while (IsItEndOfWeekEnd(DateFrom)) {

            DateFrom = IncreaseDateByOneDay(DateFrom);
        }

        return DateFrom;*/
    }


    bool IsItEndOfWeek(short dayOrder) {

        return (dayOrder == 6) ? true : false;
    }
    bool IsItEndOfWeekEnd(short dayOrder) {

        return (dayOrder == 6 || dayOrder == 5) ? true : false;
    }
    bool IsItBusinessDay(short dayOrder) {

        return !IsItEndOfWeekEnd(dayOrder);
    }
    short DaysUntilTheEndOfWeek(clsDate Date) {

        short dayOrder = dayOfWeekOrder(Date);

        return 6 - dayOrder;
    }
    short DaysUntilTheEndOfMonth(clsDate Date) {

        clsDate EndOfMonthDate;
        EndOfMonthDate._Day = NumberOfDaysInAMonth(Date._Month, Date._Year);

        EndOfMonthDate._Month = Date._Month;

        EndOfMonthDate._Year = Date._Year;

        return GetDifferenceInDays(Date, EndOfMonthDate, true);
        //  return NumberOfDaysInAMonth(Date.Month, Date.Year) - Date.Day ;
    }
    short DaysUntilTheEndOfYear(clsDate Date) {

        clsDate EndOfMonthDate;
        EndOfMonthDate._Day = 31;
        EndOfMonthDate._Month = 12;
        EndOfMonthDate._Year = Date._Year;

        return GetDifferenceInDays(Date, EndOfMonthDate, true);

        // return 365 - NumberOfDaysInYear(Date.Year, Date.Month, Date.Day) ;
    }


    clsDate IncreaseDateByOneDay(clsDate Date)
    {
        if (IsLastDayInMonth(Date))
        {
            if (IsLastMonthInYear(Date._Month))
            {
                Date._Month = 1;
                Date._Day = 1;
                Date._Year++;
            }
            else
            {
                Date._Day = 1;
                Date._Month++;
            }
        }
        else
        {
            Date._Day++;
        }
        return Date;
    }
    clsDate IncreaseDateByOneWeek(clsDate Date)
    {
        for (int i = 1; i <= 7; i++)
        {
            Date = IncreaseDateByOneDay(Date);
        }
        return Date;
    }
    clsDate IncreaseDateByXWeeks(short Weeks, clsDate Date)
    {
        for (short i = 1; i <= Weeks; i++)
        {
            Date = IncreaseDateByOneWeek(Date);
        }
        return Date;
    }
    clsDate IncreaseDateByOneMonth(clsDate Date)
    {
        if (Date._Month == 12)
        {
            Date._Month = 1;
            Date._Year++;
        }
        else
        {
            Date._Month++;
        }
        
            short NumberOfDaysInCurrentMonth =
            NumberOfDaysInAMonth(Date._Month, Date._Year);
        if (Date._Day > NumberOfDaysInCurrentMonth)
        {
            Date._Day = NumberOfDaysInCurrentMonth;
        }
        return Date;
    }
    clsDate IncreaseDateByXDays(short Days, clsDate Date)
    {
        for (short i = 1; i <= Days; i++)
        {
            Date = IncreaseDateByOneDay(Date);
        }
        return Date;
    }
    clsDate IncreaseDateByXMonths(short Months, clsDate Date)
    {
        for (short i = 1; i <= Months; i++)
        {
            Date = IncreaseDateByOneMonth(Date);
        }
        return Date;
    }
    clsDate IncreaseDateByOneYear(clsDate Date)
    {
        Date._Year++;
        return Date;
    }
    clsDate IncreaseDateByXYears(short Years, clsDate Date)
    {
        for (short i = 1; i <= Years; i++)
        {
            Date = IncreaseDateByOneYear(Date);
        }
        return Date;
    }
    clsDate IncreaseDateByXYearsFaster(short Years, clsDate Date)
    {
        Date._Year += Years;
        return Date;
    }
    clsDate IncreaseDateByOneDecade(clsDate Date)
    {
        //Period of 10 years
        Date._Year += 10;
        return Date;
    }
    clsDate IncreaseDateByXDecades(short Decade, clsDate Date)
    {
        for (short i = 1; i <= Decade * 10; i++)
        {
            Date = IncreaseDateByOneYear(Date);
        }
        return Date;
    }
    clsDate IncreaseDateByXDecadesFaster(short Decade, clsDate Date)
    {
        Date._Year += Decade * 10;
        return Date;
    }
    clsDate IncreaseDateByOneCentury(clsDate Date)
    {
        //Period of 100 years
        Date._Year += 100;
        return Date;
    }
    clsDate IncreaseDateByOneMillennium(clsDate Date)
    {
        //Period of 1000 years
        Date._Year += 1000;
        return Date;
    }

    ///
    clsDate DecreaseDateByOneDay(clsDate Date)
    {
        if (Date._Day == 1)
        {
            if (Date._Month == 1)
            {
                Date._Month = 12;
                Date._Day = 31;
                Date._Year--;
            }
            else
            {
                Date._Month--;
                Date._Day = NumberOfDaysInAMonth(Date._Month, Date._Year);

            }
        }
        else
        {
            Date._Day--;
        }
        return Date;
    }
    clsDate DecreaseDateByXDays(short number, clsDate Date)
    {

        for (int i = 0; i < number; i++)
        {
            Date = DecreaseDateByOneDay(Date);
        }

        return Date;
    }
    clsDate DecreaseDateByOneWeek(clsDate Date)
    {

        for (int i = 0; i < 7; i++)
        {
            Date = DecreaseDateByOneDay(Date);
        }

        return Date;
    }
    clsDate DecreaseDateByXWeeks(short number, clsDate Date)
    {

        for (int i = 0; i < number; i++)
        {
            Date = DecreaseDateByOneWeek(Date);
        }

        return Date;
    }
    clsDate DecreaseDateByOneMonth(clsDate Date)
    {

        if (Date._Month == 1)
        {
            Date._Month = 12;
            Date._Year--;
        }
        else
        {
            Date._Month--;
        }


        short  NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(Date._Month, Date._Year);

        if (NumberOfDaysInCurrentMonth < Date._Day)
        {
            Date._Day = NumberOfDaysInCurrentMonth;
        }


        return Date;
    }
    clsDate DecreaseDateByXMonths(short number, clsDate Date)
    {

        for (int i = 0; i < number; i++)
        {
            Date = DecreaseDateByOneMonth(Date);
        }

        return Date;
    }
    clsDate DecreaseDateByOneYear(clsDate Date)
    {

        Date._Year--;

        return Date;
    }
    clsDate DecreaseDateByXYears(short number, clsDate Date)
    {

        for (int i = 0; i < number; i++)
        {
            Date = DecreaseDateByOneYear(Date);
        }

        return Date;
    }
    clsDate DecreaseDateByXYearsFaster(short number, clsDate Date)
    {

        Date._Year -= number;

        return Date;
    }
    clsDate DecreaseDateByOneDecade(clsDate Date)
    {

        Date._Year -= 10;

        return Date;
    }
    clsDate DecreaseDateByXDecades(short number, clsDate Date)
    {

        for (int i = 0; i < number * 10; i++)
        {
            Date = DecreaseDateByOneYear(Date);
        }

        return Date;
    }
    clsDate DecreaseDateByXDecadesFaster(short number, clsDate Date)
    {

        Date._Year -= number * 10;

        return Date;
    }
    clsDate DecreaseDateByOneCentury(clsDate Date)
    {

        Date._Year -= 100;

        return Date;
    }
    clsDate DecreaseDateByOneMillennium(clsDate Date)
    {

        Date._Year -= 1000;

        return Date;
    }

    //void printMonthCalender(short Year,short Month) {
//
//
//    short numberOfMonth = NumberOfDaysInAMonth(Month,Year);
//
//    short current = dayOfWeekOrder(Year,Month, 1);
//    cout << dayName(current) << endl;
//    
//    printf("\n-----------------%s-----------------\n", monthName(Month-1).c_str());
//
//    printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");
//
//    int counter = 0;
//    for (short i = 0; i < current; i++){
//    
//        counter++;
//        printf("     ");
//    }
//   
//
//    for (short j = 1; j <= numberOfMonth; j++)
//    {
//        printf("%5d", j);
//
//        if (++counter == 7)
//        {
//            counter = 0;
//            printf("\n");
//        }
//    }
//
//    printf("\n------------------------------------\n");
//}
//
//void printAllMonthsCalender(short Year) {
//
//    printf("\n _________________________________\n\n");
//    printf(" Calendar - %d\n", Year);
//    printf(" _________________________________\n");
//
//    for (short i = 1; i <= 12; i++)
//    {
//        printMonthCalender(Year, i);
//    }
//
//}


}
