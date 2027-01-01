#include "transform.h"

#define TOKEN(name) findArgument(token->arguments, name)
#define ARG(name) transformArgument(token->arguments, name)
#define FILL_ARG(name, inputs) fillArgument(token->arguments, name, inputs)

InputContext::InputContext(InputContext* parent, const std::unordered_map<const Parser::InputDef*, Engine::ValueObject*>& inputs) :
    parent(parent), inputs(inputs), inputMap(new Engine::InputMap()) {}

Engine::Input* InputContext::createInput(const Parser::InputDef* definition)
{
    if (inputs.count(definition))
    {
        return inputMap->addInput(inputs.at(definition));
    }

    return parent->createInput(definition);
}

LambdaContext::LambdaContext(LambdaContext* parent, const std::unordered_set<std::string>& inputs) :
    parent(parent), inputs(inputs), inputMap(new Engine::FillableMap()) {}

Engine::Fillable* LambdaContext::createFillable(const std::string& input)
{
    if (inputs.count(input))
    {
        return inputMap->addInput(input);
    }

    return parent->createFillable(input);
}

TokenTransformer::TokenTransformer(const Path& sourcePath, Engine::InputManager* inputManager) :
    sourcePath(sourcePath), inputManager(inputManager) {}

TokenTransformer::~TokenTransformer()
{
    while (inputContext)
    {
        const InputContext* current = inputContext;

        inputContext = inputContext->parent;

        delete current;
    }

    while (lambdaContext)
    {
        const LambdaContext* current = lambdaContext;

        lambdaContext = lambdaContext->parent;

        delete current;
    }
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Fillable* token)
{
    return lambdaContext->createFillable(token->name);
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Value* token)
{
    return new Engine::Value(token->value);
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Constant* token)
{
    return new Engine::ValueChar(token->value);
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Boolean* token)
{
    return new Engine::Value(token->value ? 1 : 0);
}

Engine::ValueObject* TokenTransformer::transform(const Parser::String* token)
{
    return new Engine::String(token->str);
}

Engine::ValueObject* TokenTransformer::transform(const Parser::VariableDef* token)
{
    Engine::ValueObject* value = token->value->transform(this);

    currentVariables[token] = value;

    allVariables.push_back(value);

    return nullptr;
}

Engine::ValueObject* TokenTransformer::transform(const Parser::VariableRef* token)
{
    Engine::ValueObject* value = currentVariables.at(token->definition);

    if (const Engine::Value* valueConst = dynamic_cast<Engine::Value*>(value))
    {
        return new Engine::Value(valueConst->value);
    }

    return new Engine::Variable(value);
}

Engine::ValueObject* TokenTransformer::transform(const Parser::InputRef* token)
{
    return inputContext->createInput(token->definition);
}

Engine::ValueObject* TokenTransformer::transform(const Parser::List* token)
{
    std::vector<Engine::ValueObject*> objects;

    for (const Parser::Token* value : token->values)
    {
        objects.push_back(value->transform(this));
    }

    return new Engine::List(objects);
}

Engine::ValueObject* TokenTransformer::transform(const Parser::ParenthesizedExpression* token)
{
    return token->value->transform(this);
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Negate* token)
{
    return new Engine::ValueNegate(token->value->transform(this));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Time* token)
{
    return new Engine::Time();
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Hold* token)
{
    return new Engine::Hold(ARG("value"), ARG("length"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::LFO* token)
{
    return new Engine::LFO(ARG("from"), ARG("to"), ARG("length"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Sweep* token)
{
    return new Engine::Sweep(ARG("from"), ARG("to"), ARG("length"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Sequence* token)
{
    return new Engine::Sequence(ARG("values"), ARG("order"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Envelope* token)
{
    return new Engine::Envelope(ARG("from"), ARG("to"), ARG("attack"), ARG("sustain"), ARG("release"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Repeat* token)
{
    return new Engine::Repeat(ARG("value"), ARG("repeats"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Random* token)
{
    return new Engine::Random(ARG("from"), ARG("to"), ARG("length"), ARG("type"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Limit* token)
{
    return new Engine::Limit(ARG("value"), ARG("min"), ARG("max"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Trigger* token)
{
    return new Engine::Trigger(ARG("condition"), ARG("value"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::If* token)
{
    return new Engine::If(ARG("condition"), ARG("is-true"), ARG("is-false"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Not* token)
{
    return new Engine::Not(ARG("value"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::All* token)
{
    return new Engine::All(new Engine::MultiList(ARG("values")));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Any* token)
{
    return new Engine::Any(new Engine::MultiList(ARG("values")));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::None* token)
{
    return new Engine::None(new Engine::MultiList(ARG("values")));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Min* token)
{
    return new Engine::Min(new Engine::MultiList(ARG("values")));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Max* token)
{
    return new Engine::Max(new Engine::MultiList(ARG("values")));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Round* token)
{
    return new Engine::Round(ARG("value"), ARG("step"), ARG("direction"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Absolute* token)
{
    return new Engine::Absolute(ARG("value"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Modulo* token)
{
    return new Engine::Modulo(ARG("value"), ARG("divisor"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Logarithm* token)
{
    return new Engine::Logarithm(ARG("value"), ARG("base"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Amplitude* token)
{
    return new Engine::Amplitude(ARG("source"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Map* token)
{
    return new Engine::Map(new Engine::MultiList(ARG("values")), FILL_ARG("template", { "value" }));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Sine* token)
{
    return new Engine::Sine(ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")), ARG("frequency"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Square* token)
{
    return new Engine::Square(ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")), ARG("frequency"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Triangle* token)
{
    return new Engine::Triangle(ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")), ARG("frequency"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Saw* token)
{
    return new Engine::Saw(ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")), ARG("frequency"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Oscillator* token)
{
    return new Engine::CustomOscillator(ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")), ARG("frequency"), FILL_ARG("waveform", { "phase" }));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Noise* token)
{
    return new Engine::Noise(ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Sample* token)
{
    Engine::ResourceLocator* locator = new Engine::ResourceLocator(ARG("file"));

    locator->loadResources(TOKEN("file")->location);

    return new Engine::Sample(ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")), locator, ARG("start"), ARG("length"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Granulate* token)
{
    Engine::ResourceLocator* locator = new Engine::ResourceLocator(ARG("sample"));

    locator->loadResources(TOKEN("sample")->location);

    return new Engine::Granulate(ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")), locator, ARG("grains"), ARG("length"), FILL_ARG("shape", { "position" }));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Input* token)
{
    return new Engine::InputSource(inputManager, ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Group* token)
{
    return new Engine::Group(ARG("volume"), ARG("pan"), new Engine::MultiList(ARG("effects")), new Engine::MultiList(ARG("sources")));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::EffectGroup* token)
{
    return new Engine::EffectGroup(ARG("mix"), new Engine::MultiList(ARG("effects")));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Delay* token)
{
    return new Engine::Delay(ARG("mix"), ARG("delay"), ARG("feedback"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Comb* token)
{
    return new Engine::Comb(ARG("mix"), ARG("delay"), ARG("feedback"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::AllPass* token)
{
    return new Engine::AllPass(ARG("mix"), ARG("delay"), ARG("feedback"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::LowPass* token)
{
    return new Engine::LowPass(ARG("threshold"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Reverb* token)
{
    return new Engine::Reverb(ARG("mix"), ARG("length"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Decimate* token)
{
    return new Engine::Decimate(ARG("samples"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::Distort* token)
{
    return new Engine::Distort(ARG("amount"), ARG("type"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::CallUser* token)
{
    std::unordered_map<const Parser::InputDef*, Engine::ValueObject*> inputs;

    for (const Parser::InputDef* input : token->function->inputs)
    {
        inputs[input] = transformArgument(token->arguments, input->string());
    }

    inputContext = new InputContext(inputContext, inputs);

    for (size_t i = 0; i < token->function->program->instructions.size() - 1; i++)
    {
        const Parser::Token* instruction = token->function->program->instructions[i];

        if (instruction->type()->baseType() == Parser::TypeConstant::None)
        {
            instruction->transform(this);
        }
    }

    Engine::Call* call = new Engine::Call(inputContext->inputMap, token->function->program->instructions.back()->transform(this));

    const InputContext* current = inputContext;

    inputContext = inputContext->parent;

    delete current;

    return call;
}

Engine::ValueObject* TokenTransformer::transform(const Parser::AddAlias* token)
{
    return foldAlias<Engine::ValueAdd>(ARG("a"), ARG("b"), [](const double a, const double b)
    {
        return a + b;
    });
}

Engine::ValueObject* TokenTransformer::transform(const Parser::SubtractAlias* token)
{
    return foldAlias<Engine::ValueSubtract>(ARG("a"), ARG("b"), [](const double a, const double b)
    {
        return a - b;
    });
}

Engine::ValueObject* TokenTransformer::transform(const Parser::MultiplyAlias* token)
{
    return foldAlias<Engine::ValueMultiply>(ARG("a"), ARG("b"), [](const double a, const double b)
    {
        return a * b;
    });
}

Engine::ValueObject* TokenTransformer::transform(const Parser::DivideAlias* token)
{
    return foldAlias<Engine::ValueDivide>(ARG("a"), ARG("b"), [](const double a, const double b)
    {
        if (b == 0)
        {
            return 0.0;
        }

        return a / b;
    });
}

Engine::ValueObject* TokenTransformer::transform(const Parser::PowerAlias* token)
{
    return foldAlias<Engine::ValuePower>(ARG("a"), ARG("b"), [](const double a, const double b)
    {
        return pow(a, b);
    });
}

Engine::ValueObject* TokenTransformer::transform(const Parser::EqualAlias* token)
{
    return new Engine::ValueEquals(ARG("a"), ARG("b"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::LessAlias* token)
{
    return new Engine::ValueLess(ARG("a"), ARG("b"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::GreaterAlias* token)
{
    return new Engine::ValueGreater(ARG("a"), ARG("b"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::LessEqualAlias* token)
{
    return new Engine::ValueLessEqual(ARG("a"), ARG("b"));
}

Engine::ValueObject* TokenTransformer::transform(const Parser::GreaterEqualAlias* token)
{
    return new Engine::ValueGreaterEqual(ARG("a"), ARG("b"));
}

Engine::Program* TokenTransformer::transform(const Parser::Program* token)
{
    std::vector<Engine::ValueObject*> sources;

    for (const Parser::Token* instruction : token->instructions)
    {
        switch (instruction->type()->baseType())
        {
            case Parser::TypeConstant::AudioSource:
                sources.push_back(instruction->transform(this));

                break;

            case Parser::TypeConstant::None:
                instruction->transform(this);

                break;
        }
    }

    return new Engine::Program(allVariables, sources);
}

const Parser::SharedToken TokenTransformer::findArgument(const Parser::ArgumentList* arguments, const std::string& name) const
{
    for (const Parser::Argument* argument : arguments->arguments)
    {
        if (argument->name == name)
        {
            return argument->value;
        }
    }

    return nullptr;
}

Engine::ValueObject* TokenTransformer::transformArgument(const Parser::ArgumentList* arguments, const std::string& name)
{
    return findArgument(arguments, name)->transform(this);
}

Engine::Lambda* TokenTransformer::fillArgument(const Parser::ArgumentList* arguments, const std::string& name, const std::unordered_set<std::string>& inputs)
{
    lambdaContext = new LambdaContext(lambdaContext, inputs);

    Engine::Lambda* argument = new Engine::Lambda(lambdaContext->inputMap, transformArgument(arguments, name));

    const LambdaContext* current = lambdaContext;

    lambdaContext = lambdaContext->parent;

    delete current;

    return argument;
}
