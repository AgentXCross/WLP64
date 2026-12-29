// Encoding Phase: Outputs ARMCOM file
#pragma once

#include "resolve.h"
#include "../shared/armcom.h"

namespace WLP64::Assembler {

Shared::ARMCOM encode(const ResolvedAssembly &assembly);

}
