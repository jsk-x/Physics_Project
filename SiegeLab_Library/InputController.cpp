#include "InputController.h"
#include "raylib.h"

InputController::InputsSnapshot InputController::capture()
{
    m_snapshot.mouseDelta = GetMouseDelta();

    for (int i = 0; i < (unsigned)InputKey::kCount; ++i)
        m_snapshot.keys[i] = IsKeyDown(raylibKeys[i]);

    if (IsMouseButtonDown(1)) m_snapshot.isMouseButtonDown = true;

    return m_snapshot;
}
