#pragma once

namespace NativeTestRunner::Core
{
    enum class TestStatus { Pass, Fail, Error, Skip };
    enum class RunStatus { Pass, Fail, Error, Incomplete };
}
