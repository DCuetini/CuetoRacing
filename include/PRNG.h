#pragma once
#include <cstdint>


//formula: X(n+1) = (a * X(n) + c) mod 2^32
//a = 1664525   multiplicador 
//c = 1013904223 incremento
//m = 2^32      modulo implicito
class PRNG 
{
public:
    explicit PRNG(uint32_t seed = 42) : state(seed) {}

    uint32_t next() 
    {
        state = 1664525u * state + 1013904223u;
        return state;
    }

    //float en [0.0, 1.0)
    float nextFloat() 
    {
        return static_cast<float>(next()) / 4294967295.0f;
    }

    //entero en [min, max]
    int nextInt(int min, int max)
    {
        if (min >= max) return min;
        return min + static_cast<int>(next() % static_cast<uint32_t>(max - min + 1));
    }

    void setSeed(uint32_t seed) { state = seed; }

private:
    uint32_t state;
};
