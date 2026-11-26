// Copyright (c) Oliver Lau <ola@heise.de>, Heise Medien GmbH & Co. KG
// All rights reserved.

#include "rng-assessor.h"
#include "test/poker-knuth.h"

////////////////////////////////////////////////////////////
/////
///// POKER TEST
/////
////////////////////////////////////////////////////////////
void test_poker_knuth(void)
{
    if (!quiet)
        std::cout << "POKER TEST (a la Knuth)" << std::endl;
    double p = randomtools::poker_test_knuth<variate_t>(r, r_min, r_max);
    if (!quiet)
        std::cout << " ... " << std::flush
                  << "p = " << std::setprecision(5) << std::setw(9) << std::left << p << " "
                  << " " << (((alpha < p) && (p < (1-alpha)))? "OK" : "NICHT BESTANDEN")
                  << '.' << std::endl;
    if (!quiet)
        std::cout << std::endl;
}
