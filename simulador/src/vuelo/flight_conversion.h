#pragma once
#include <dlfdm/defines.h>          // trae dlfdm::AircraftState, el estado que calcula el FDM
#include "common/world_pose.h"      // trae WorldPose, la pose en los ejes de la escena

// recibe el estado del FDM, en ejes NED, y devuelve la world_pose, en ejes de OpenGL.
WorldPose to_world(const dlfdm::AircraftState& ned);
