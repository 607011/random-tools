// Copyright (c) Oliver Lau <ola@heise.de>, Heise Medien GmbH & Co. KG
// All rights reserved.


#ifndef __ABSTRACTNUMBERGENERATOR_H_
#define __ABSTRACTNUMBERGENERATOR_H_

#include <cstdio>
#include <ctime>
#include <cstdlib>
#include <limits>

namespace randomtools {

    template <typename VariateType>
    class RandomNumberGenerator
    {
    public:
        RandomNumberGenerator(void) {}
        virtual ~RandomNumberGenerator() {}
        virtual VariateType operator()(void) = 0;
        virtual void seed(VariateType) { }
        virtual inline VariateType min(void) const { return std::numeric_limits<VariateType>::min(); }
        virtual inline VariateType max(void) const { return std::numeric_limits<VariateType>::max(); }

        static VariateType makeSeed(void);
    };

    template <typename VariateType>
    VariateType RandomNumberGenerator<VariateType>::makeSeed(void)
    {
        VariateType seed;
        FILE *fp = fopen("/dev/urandom", "r");
        if (fp != NULL)
        {
            size_t rc = fread(&seed, sizeof(VariateType), 1, fp);
            if (rc == 0)
                seed = (VariateType) time(nullptr);
            fclose(fp);
        }
        else
        {
            seed = (VariateType) rand();
        }
        return seed;
    }


    typedef RandomNumberGenerator<unsigned long long> UInt64RandomNumberGenerator;
    typedef RandomNumberGenerator<unsigned int> UIntRandomNumberGenerator;
};

#endif //  __ABSTRACTNUMBERGENERATOR_H_
