// Copyright (c) Oliver Lau <ola@heise.de>, Heise Medien GmbH & Co. KG
// All rights reserved.

#include <iostream>
#include <iomanip>
#include <cstdlib>

#include "rng-assessor.h"
#include "test/autocorr.h"


////////////////////////////////////////////////////////////
/////
///// AUTOCORRELATION TEST
/////
////////////////////////////////////////////////////////////
void test_autocorrelation(void)
{
    int counts;
    if (!quiet)
        std::cout << "AUTOCORRELATION TEST" << std::endl << " ... " << std::flush;

    int notPassed = randomtools::autocorrelation_test<variate_t>(r, r_min, r_max, counts);

    if (!quiet)
    {
        if (notPassed == 0)
        {
            std::cout << "OK." << std::endl;
        }
        else
        {
            std::cout << "NICHT BESTANDEN. " << notPassed << " von " << counts
                << " Bl�cken (" << std::setprecision(3) << 100 * (float)notPassed / counts << "%)" << std::endl
                << "     " << ((notPassed == 1)? "enthaelt" : "enthalten")
                << " nicht die geforderte Anzahl Bits (2326..2674)" << std::endl;
        }
        std::cout << std::endl;
    }
}
