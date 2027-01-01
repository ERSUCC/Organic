#pragma once

#include <limits>

#include "exception.h"
#include "input.h"
#include "otest.h"
#include "parse.h"
#include "path.h"
#include "resolve.h"
#include "source.h"
#include "test.h"
#include "test_utils.h"
#include "token.h"
#include "transform.h"

struct TestValue : public Test
{
    ~TestValue();

    static void run(TestTracker* tracker);

protected:
    void test() override;

private:
    TestValue(TestTracker* tracker);

    void expectValue(const OTest* info);

    Engine::InputManager* inputManager;

};
