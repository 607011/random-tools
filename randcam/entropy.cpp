// Copyright (c) Oliver Lau <ola@heise.de>, Heise Medien GmbH & Co. KG
// All rights reserved.

#include <array>
#include <cmath>
#include <cstddef>

double entropy(const unsigned char *data, const std::size_t size) {
  if (size == 0)
    return 0.0;

  std::array<std::size_t, 256> histogram{};
  for (std::size_t i = 0; i < size; ++i) {
    ++histogram[data[i]];
  }

  double entropy_bits = 0.0;
  for (const std::size_t count : histogram) {
    if (count == 0)
      continue;
    const double probability =
        static_cast<double>(count) / static_cast<double>(size);
    entropy_bits -= probability * std::log2(probability);
  }

  return entropy_bits / 8.0;
}
