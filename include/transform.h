#pragma once

#include <functional>
#include <stddef.h>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "controller.h"
#include "input.h"
#include "object.h"
#include "path.h"
#include "program.h"
#include "resource.h"
#include "token.h"
#include "token_decls.h"
#include "types.h"
#include "utils.h"

struct InputContext
{
    InputContext(InputContext* parent, const std::unordered_map<const Parser::InputDef*, Engine::ValueObject*>& inputs);

    Engine::Input* createInput(const Parser::InputDef* definition);

    InputContext* parent;

    Engine::InputMap* inputMap;

private:
    const std::unordered_map<const Parser::InputDef*, Engine::ValueObject*> inputs;

};

struct LambdaContext
{
    LambdaContext(LambdaContext* parent, const std::unordered_set<std::string>& inputs);

    Engine::Fillable* createFillable(const std::string& input);

    LambdaContext* parent;

    Engine::FillableMap* inputMap;

private:
    const std::unordered_set<std::string> inputs;

};

struct TokenTransformer
{
    TokenTransformer(const Path& sourcePath, Engine::InputManager* inputManager);
    ~TokenTransformer();

    Engine::ValueObject* transform(const Parser::Value* token);
    Engine::ValueObject* transform(const Parser::Constant* token);
    Engine::ValueObject* transform(const Parser::Boolean* token);
    Engine::ValueObject* transform(const Parser::String* token);
    Engine::ValueObject* transform(const Parser::VariableDef* token);
    Engine::ValueObject* transform(const Parser::VariableRef* token);
    Engine::ValueObject* transform(const Parser::InputRef* token);
    Engine::ValueObject* transform(const Parser::Fillable* token);
    Engine::ValueObject* transform(const Parser::List* token);
    Engine::ValueObject* transform(const Parser::ParenthesizedExpression* token);
    Engine::ValueObject* transform(const Parser::Negate* token);
    Engine::ValueObject* transform(const Parser::Time* token);
    Engine::ValueObject* transform(const Parser::Hold* token);
    Engine::ValueObject* transform(const Parser::LFO* token);
    Engine::ValueObject* transform(const Parser::Sweep* token);
    Engine::ValueObject* transform(const Parser::Sequence* token);
    Engine::ValueObject* transform(const Parser::Envelope* token);
    Engine::ValueObject* transform(const Parser::Repeat* token);
    Engine::ValueObject* transform(const Parser::Random* token);
    Engine::ValueObject* transform(const Parser::Limit* token);
    Engine::ValueObject* transform(const Parser::Trigger* token);
    Engine::ValueObject* transform(const Parser::If* token);
    Engine::ValueObject* transform(const Parser::Not* token);
    Engine::ValueObject* transform(const Parser::All* token);
    Engine::ValueObject* transform(const Parser::Any* token);
    Engine::ValueObject* transform(const Parser::None* token);
    Engine::ValueObject* transform(const Parser::Min* token);
    Engine::ValueObject* transform(const Parser::Max* token);
    Engine::ValueObject* transform(const Parser::Round* token);
    Engine::ValueObject* transform(const Parser::Absolute* token);
    Engine::ValueObject* transform(const Parser::Modulo* token);
    Engine::ValueObject* transform(const Parser::Logarithm* token);
    Engine::ValueObject* transform(const Parser::Amplitude* token);
    Engine::ValueObject* transform(const Parser::Map* token);
    Engine::ValueObject* transform(const Parser::Sine* token);
    Engine::ValueObject* transform(const Parser::Square* token);
    Engine::ValueObject* transform(const Parser::Triangle* token);
    Engine::ValueObject* transform(const Parser::Saw* token);
    Engine::ValueObject* transform(const Parser::Oscillator* token);
    Engine::ValueObject* transform(const Parser::Noise* token);
    Engine::ValueObject* transform(const Parser::Sample* token);
    Engine::ValueObject* transform(const Parser::Granulate* token);
    Engine::ValueObject* transform(const Parser::Input* token);
    Engine::ValueObject* transform(const Parser::Group* token);
    Engine::ValueObject* transform(const Parser::EffectGroup* token);
    Engine::ValueObject* transform(const Parser::Delay* token);
    Engine::ValueObject* transform(const Parser::Comb* token);
    Engine::ValueObject* transform(const Parser::AllPass* token);
    Engine::ValueObject* transform(const Parser::LowPass* token);
    Engine::ValueObject* transform(const Parser::Reverb* token);
    Engine::ValueObject* transform(const Parser::Decimate* token);
    Engine::ValueObject* transform(const Parser::Distort* token);
    Engine::ValueObject* transform(const Parser::CallUser* token);
    Engine::ValueObject* transform(const Parser::AddAlias* token);
    Engine::ValueObject* transform(const Parser::SubtractAlias* token);
    Engine::ValueObject* transform(const Parser::MultiplyAlias* token);
    Engine::ValueObject* transform(const Parser::DivideAlias* token);
    Engine::ValueObject* transform(const Parser::PowerAlias* token);
    Engine::ValueObject* transform(const Parser::EqualAlias* token);
    Engine::ValueObject* transform(const Parser::LessAlias* token);
    Engine::ValueObject* transform(const Parser::GreaterAlias* token);
    Engine::ValueObject* transform(const Parser::LessEqualAlias* token);
    Engine::ValueObject* transform(const Parser::GreaterEqualAlias* token);

    Engine::Program* transform(const Parser::Program* token);

private:
    const Parser::SharedToken findArgument(const Parser::ArgumentList* arguments, const std::string& name) const;

    Engine::ValueObject* transformArgument(const Parser::ArgumentList* arguments, const std::string& name);

    Engine::Lambda* fillArgument(const Parser::ArgumentList* arguments, const std::string& name, const std::unordered_set<std::string>& inputs);

    template <typename T> Engine::ValueObject* foldAlias(Engine::ValueObject* a, Engine::ValueObject* b, const std::function<double(const double, const double)>& op) const
    {
        const Engine::Value* value1 = dynamic_cast<Engine::Value*>(a);
        const Engine::Value* value2 = dynamic_cast<Engine::Value*>(b);

        if (value1 && value2)
        {
            Engine::Value* folded = new Engine::Value(op(value1->value, value2->value));

            delete a;
            delete b;

            return folded;
        }

        return new T(a, b);
    }

    const Path sourcePath;

    Engine::InputManager* inputManager;

    std::unordered_map<const Parser::VariableDef*, Engine::ValueObject*> currentVariables;

    std::vector<Engine::ValueObject*> allVariables;

    InputContext* inputContext = nullptr;
    LambdaContext* lambdaContext = nullptr;

};
