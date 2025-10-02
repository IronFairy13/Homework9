
#include "async/async.h"
#include <iostream>
#include <string>

int main(int argc, char *argv[])
{

  if (argc != 2)
  {
    std::cerr << "Usage: bulk <N>\n";
    return 1;
  }

  std::size_t N{};
  try
  {
    N = static_cast<std::size_t>(std::stoul(argv[1]));
  }
  catch (...)
  {
    std::cerr << "Invalid N\n";
    return 1;
  }

  if (N == 0)
  {
    std::cerr << "Invalid N\n";
    return 1;
  }

  auto handle = async::connect(N);

  std::string line;
  while (std::getline(std::cin, line))
  {
    std::string payload = line;
    payload.push_back('\n');
    async::receive(handle, payload.data(), payload.size());
  }

  async::disconnect(handle);

  return 0;
}
