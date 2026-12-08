#include "Game/Game.hpp"

#include <SodaEngine/Logger.hpp>

int main(int argc, char *argv[])
{
  Game game{};

  if(!game.Initialize("Soda Test"))
  {
    SD_LOG_CRITICAL("Failed To Initialize Application");
    return -1;
  }

  // Run doesn't stop until EVENT_Close occurs`
  game.Run();
  game.Quit();

  return 0;
}
