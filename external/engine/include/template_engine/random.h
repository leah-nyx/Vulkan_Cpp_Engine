/**
 * @file random.h
 * @brief Defines functions for generating random numbers in the Template Engine game.
 *
 * @ingroup random
 *
 * @details This file contains the declaration of functions for generating random numbers in the Template Engine game.
 * It includes the necessary headers from the `<chrono>` and `<random>` libraries for time-based seed generation and random number generation.
 *
 * @example
 * The following example shows how to generate random numbers:
 *
 * @code{.cpp}
 * // Generate a random number between 0 and 1
 * float randomValue = Random::Get(0.0f, 1.0f);
 *
 * // Generate a random integer between 1 and 10
 * int randomInt = Random::Get(1, 10);
 * @endcode
 *
 * @note The merseene twister `mt` is initialized when the file is included, and therefore should not be initialized in your code.
 *
 * @see Template::Random
 */

#pragma once

#include <chrono>
#include <random>

namespace Template
{
    /**
     * @brief The random number generator namespace.
     *
     * @ingroup random
     *
     * @details The Random namespace provides functions for generating random numbers in the Template Engine game.
     * It includes the necessary headers from the `<chrono>` and `<random>` libraries for time-based seed generation and random number generation.
     */
    namespace Random
    {
        /**
         * @brief Generates a random number generator with a time-based seed.
         * @ingroup random
         *
         * @details This function generates a random number generator with a time-based seed using the `<chrono>` and `<random>` libraries.
         *
         * @return A `std::mt19937` random number generator.
         *
         * @note The `std::mt19937` random number generator is a mersenne twister engine, which is a pseudo-random number generator.
         *
         * @note This function seeds the random number generator, and therefore should only be called once.
         * It is called when the mt variable is initialized, and therefore should not be called in your code.
         *
         * @see https://en.cppreference.com/w/cpp/numeric/random/mersenne_twister_engine
         */
        inline std::mt19937 Generate()
        {
            std::random_device rd;

            std::seed_seq seed { static_cast<std::seed_seq::result_type>(std::chrono::system_clock::now().time_since_epoch().count()),
                                 rd(), rd(), rd(), rd(), rd(), rd(), rd() };

            return std::mt19937 { seed };
        }
        
        /**
         * @brief The random number generator used for generating random numbers.
         * @ingroup random
         *
         * @details This is the random number generator used for generating random numbers in the Template Engine game.
         * It is initialized with a time-based seed using the `Generate()` function.
         *
         * @note This variable is initialized when the mt variable is initialized, and therefore should not be initialized in your code.
         *
         * @see Template::Random::Generate()
         */
        inline std::mt19937 mt { Generate() };

        /**
         * @brief Generates a random number between the specified minimum and maximum values.
         * @ingroup random
         *
         * @details This function generates a random number between the specified minimum and maximum values using the `std::uniform_real_distribution` class.
         *
         * @tparam T The type of the minimum value.
         * @tparam U The type of the maximum value.
         * @param min The minimum value.
         * @param max The maximum value.
         * @return A random number between the minimum and maximum values.
         */
        template <typename T, typename U>
        inline typename std::common_type<T, U>::type Get(T min, U max)
        {
            using V = typename std::common_type<T, U>::type;
            return std::uniform_real_distribution<V> { static_cast<V>(min), static_cast<V>(max) }(mt);
        }
    } // namespace Random
} // namespace Template