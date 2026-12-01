#include <iostream>
#include"clsLoginScreen.h"
#include"clsStringInputValidation.h"
int main() 
{
   while (clsLoginScreen::ShowLoginScreen())
    {
       //It will show login screen again after The User log out :)
    };


    return 0;
}