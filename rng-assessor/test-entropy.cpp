// Copyright (c) Oliver Lau <ola@heise.de>, Heise Medien GmbH & Co. KG
// All rights reserved.

#include "rng-assessor.h"
#include "test/entropy.h"

////////////////////////////////////////////////////////////
/////
///// ENTROPY TEST
/////
////////////////////////////////////////////////////////////
void test_entropy(void)
{
    if (!quiet)
        std::cout << "ENTROPIE" << std::endl
        << " ... " << std::flush;

    double entropy = randomtools::entropy_test<variate_t>(r, r_min, r_max);

    if (!quiet)
    {
        std::cout << std::setprecision(std::numeric_limits<double>::digits10)
            << (8*entropy) << " Bits pro Byte" << std::endl;
        std::cout << std::endl;
    }
}
