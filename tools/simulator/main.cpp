#include <MeanFilterLib.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
int main(int argc, char** argv) {
  const std::string dir = argc > 1 ? argv[1] : "docs/images";
  std::ofstream svg((dir + "/signal-response.svg").c_str(), std::ios::binary);
  std::ofstream csv((dir + "/signal-response.csv").c_str(), std::ios::binary);
  if (!svg || !csv) return 1;
  svg << "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 960 420' role='img' aria-labelledby='title desc'>"
      << "<title id='title'>Moving mean with a five-sample window</title>"
      << "<desc id='desc'>Raw samples and actual MeanFilter output; a level change is smoothed over five samples.</desc>"
      << "<rect width='960' height='420' rx='20' fill='#101c2e'/>"
      << "<g font-family='Arial,sans-serif' fill='#e9f1fb'><text x='45' y='42' font-size='24'>Moving mean: five-sample window</text>"
      << "<text x='45' y='72' font-size='15'>Deterministic input processed by the production C++ header</text>"
      << "<text x='45' y='392' font-size='14'>Sample 0</text><text x='840' y='392' font-size='14'>Sample 59</text>"
      << "<text x='48' y='106' fill='#8eacc8'>200</text><text x='48' y='345' fill='#8eacc8'>80</text>"
      << "<text x='610' y='70' fill='#8bb9ff'>Raw</text><text x='700' y='70' fill='#6ee7c0'>Mean</text></g>"
      << "<path d='M85 95V350H910' stroke='#58718e' fill='none'/>";
  std::string rawPoints, filteredPoints;
  MeanFilter<double> filter(5);
  csv << "sample,raw,mean\n";
  for (int i = 0; i < 60; ++i) {
    const double input = (i < 25 ? 110 : 170) + ((i * 17) % 31 - 15);
    const double output = filter.AddValue(input);
    csv << i << ',' << input << ',' << output << '\n';
    const double x = 90 + i * 13.7;
    rawPoints += std::to_string(x) + "," + std::to_string(350 - (input - 80) * 2) + " ";
    filteredPoints += std::to_string(x) + "," + std::to_string(350 - (output - 80) * 2) + " ";
  }
  svg << "<polyline points='" << rawPoints << "' fill='none' stroke='#8bb9ff' stroke-width='2'/>"
      << "<polyline points='" << filteredPoints << "' fill='none' stroke='#6ee7c0' stroke-width='3'/></svg>\n";
  std::cout << "Generated " << dir << "/signal-response.svg and CSV\n";
}
