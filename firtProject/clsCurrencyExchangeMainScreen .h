#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>

using namespace std;


class clsCurrencyExchangeMainScreen : protected clsScreen
{

private:
    enum enCurrencyExchangeMenueOptions {
        eListCurrencys = 1, eFindUser = 2, eUpdateRate = 3,
        eCurrencyCalculator = 4, eMainMenue = 5
    };

    static short ReadCurrencyExchangeMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
        short Choice = clsInputValidate::ReadIntNumberBetween(1, 5, "Enter Number between 1 to 5? ");
        return Choice;
    }

    static void _GoBackToManageUsersMenue()
    {
        cout << "\n\nPress any key to go back to Manage Users Menue...";
        system("pause>0");
        ShowCurrencysMenue();
    }

    static void _ShowListCurrencysScreen()
    {
        cout << "\nList Will Be Here.\n";

       

    }

    static void _ShowFindUserScreen()
    {
         cout << "\nFind Screen Will Be Here.\n";
       

    }

    static void _ShowUpdateRateScreen()
    {
         cout << "\nUpdate Screen Will Be Here.\n";
        

    }

    static void _ShowCurrencyCalculatorScreen()
    {
         cout << "\nCurrency Calculator Screen Will Be Here.\n";
       
    }

    


    static void _PerformCurrencyExchangeMenueOption(enCurrencyExchangeMenueOptions CurrencyExchangeMenueOption)
    {

        switch (CurrencyExchangeMenueOption)
        {
        case enCurrencyExchangeMenueOptions::eListCurrencys:
        {
            system("cls");
            _ShowListCurrencysScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enCurrencyExchangeMenueOptions::eFindUser:
        {
            system("cls");
            _ShowFindUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enCurrencyExchangeMenueOptions::eUpdateRate:
        {
            system("cls");
            _ShowUpdateRateScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enCurrencyExchangeMenueOptions::eCurrencyCalculator:
        {
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToManageUsersMenue();
            break;
        }

  

        case enCurrencyExchangeMenueOptions::eMainMenue:
        {
            //do nothing here the main screen will handle it :-) ;
        }
        }

    }



public:


    static void ShowCurrencysMenue()
    {

       /* if (!CheckAccessRights(clsUser::enPermissions::pManageUsers))
        {
            return;
        }*/

        system("cls");
        _DrawScreenHeader("\t Manage Users Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Manage Users Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencys.\n";
        cout << setw(37) << left << "" << "\t[2] Find User.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformCurrencyExchangeMenueOption((enCurrencyExchangeMenueOptions)ReadCurrencyExchangeMenueOption());
    }


};

