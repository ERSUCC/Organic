#include "token.h"

using namespace Parser;

Token::Token(const SourceLocation& location, const Type* type) :
    location(location), staticType(type) {}

Token::~Token() {}

const SharedType Token::type() const
{
    return staticType;
}

bool Token::eof() const
{
    return false;
}

void Token::resolveTypes(TypeResolver* visitor) const {}

Engine::ValueObject* Token::transform(TokenTransformer* visitor) const
{
    return nullptr;
}

Eof::Eof(const SourceLocation& location) :
    Token(location) {}

bool Eof::eof() const
{
    return true;
}

OpenParenthesis::OpenParenthesis(const SourceLocation& location) :
    Token(location) {}

CloseParenthesis::CloseParenthesis(const SourceLocation& location) :
    Token(location) {}

OpenSquareBracket::OpenSquareBracket(const SourceLocation& location) :
    Token(location) {}

CloseSquareBracket::CloseSquareBracket(const SourceLocation& location) :
    Token(location) {}

OpenCurlyBracket::OpenCurlyBracket(const SourceLocation& location) :
    Token(location) {}

CloseCurlyBracket::CloseCurlyBracket(const SourceLocation& location) :
    Token(location) {}

Colon::Colon(const SourceLocation& location) :
    Token(location) {}

Comma::Comma(const SourceLocation& location) :
    Token(location) {}

Equals::Equals(const SourceLocation& location) :
    Token(location) {}

Operator::Operator(const SourceLocation& location, const unsigned int precedence) :
    Token(location), precedence(precedence) {}

Add::Add(const SourceLocation& location) :
    Operator(location, 1) {}

const Token* Add::makeAlias(const Token* left, const Token* right) const
{
    return new AddAlias(left, right);
}

Subtract::Subtract(const SourceLocation& location) :
    Operator(location, 1) {}

const Token* Subtract::makeAlias(const Token* left, const Token* right) const
{
    return new SubtractAlias(left, right);
}

Multiply::Multiply(const SourceLocation& location) :
    Operator(location, 2) {}

const Token* Multiply::makeAlias(const Token* left, const Token* right) const
{
    return new MultiplyAlias(left, right);
}

Divide::Divide(const SourceLocation& location) :
    Operator(location, 2) {}

const Token* Divide::makeAlias(const Token* left, const Token* right) const
{
    return new DivideAlias(left, right);
}

Power::Power(const SourceLocation& location) :
    Operator(location, 3) {}

const Token* Power::makeAlias(const Token* left, const Token* right) const
{
    return new PowerAlias(left, right);
}

BooleanOperator::BooleanOperator(const SourceLocation& location) :
    Operator(location, 0) {}

DoubleEquals::DoubleEquals(const SourceLocation& location) :
    BooleanOperator(location) {}

const Token* DoubleEquals::makeAlias(const Token* left, const Token* right) const
{
    return new EqualAlias(left, right);
}

Less::Less(const SourceLocation& location) :
    BooleanOperator(location) {}

const Token* Less::makeAlias(const Token* left, const Token* right) const
{
    return new LessAlias(left, right);
}

Greater::Greater(const SourceLocation& location) :
    BooleanOperator(location) {}

const Token* Greater::makeAlias(const Token* left, const Token* right) const
{
    return new GreaterAlias(left, right);
}

LessEqual::LessEqual(const SourceLocation& location) :
    BooleanOperator(location) {}

const Token* LessEqual::makeAlias(const Token* left, const Token* right) const
{
    return new LessEqualAlias(left, right);
}

GreaterEqual::GreaterEqual(const SourceLocation& location) :
    BooleanOperator(location) {}

const Token* GreaterEqual::makeAlias(const Token* left, const Token* right) const
{
    return new GreaterEqualAlias(left, right);
}

TypeName::TypeName(const SourceLocation& location, const Type* repType) :
    Token(location, new Parser::TypeNameType()), repType(repType) {}

Identifier::Identifier(const SourceLocation& location) :
    Token(location) {}

Value::Value(const SourceLocation& location, const double value) :
    Token(location, new NumberType()), value(value) {}

Engine::ValueObject* Value::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Constant::Constant(const SourceLocation& location, const Type* type, const unsigned char value) :
    Token(location, type), value(value) {}

Engine::ValueObject* Constant::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Boolean::Boolean(const SourceLocation& location, const bool value) :
    Token(location, new BooleanType()), value(value) {}

Engine::ValueObject* Boolean::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

String::String(const SourceLocation& location, const std::string& str) :
    Token(location, new StringType()), str(str) {}

Engine::ValueObject* String::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

VariableDef::VariableDef(const SourceLocation& location, const Token* value) :
    Identifier(location), value(value) {}

VariableDef::~VariableDef()
{
    delete value;
}

void VariableDef::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* VariableDef::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

VariableRef::VariableRef(const SourceLocation& location, const VariableDef* definition) :
    Identifier(location), definition(definition) {}

const SharedType VariableRef::type() const
{
    return definition->value->type();
}

Engine::ValueObject* VariableRef::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

InputDef::InputDef(const SourceLocation& location, const SharedType& inputType) :
    Identifier(location), inputType(inputType) {}

const SharedType InputDef::type() const
{
    return inputType;
}

InputRef::InputRef(const SourceLocation& location, const InputDef* definition) :
    Identifier(location), definition(definition) {}

const SharedType InputRef::type() const
{
    return definition->type();
}

Engine::ValueObject* InputRef::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

FunctionDef::FunctionDef(const SourceLocation& location, const std::vector<const InputDef*>& inputs, const Program* program) :
    Identifier(location), inputs(inputs), program(program) {}

FunctionDef::~FunctionDef()
{
    for (const InputDef* input : inputs)
    {
        delete input;
    }

    delete program;
}

const SharedType FunctionDef::returnType() const
{
    return program->instructions.back()->type();
}

void FunctionDef::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Fillable::Fillable(const SourceLocation& location, const std::string& name) :
    Token(location, new FillableType(this, name)), name(name) {}

void Fillable::resolveTypes(TypeResolver* visitor) const
{
    return visitor->resolveTypes(this);
}

Engine::ValueObject* Fillable::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Argument::Argument(const SourceLocation& location, const std::string& name, const SharedToken& value) :
    Token(location), name(name), value(value) {}

ArgumentList::ArgumentList(const SourceLocation& location, const std::vector<const Argument*>& arguments, const std::string& name) :
    Token(location), arguments(arguments), name(name) {}

ArgumentList::~ArgumentList()
{
    for (const Argument* argument : arguments)
    {
        delete argument;
    }
}

const Argument* ArgumentList::findArgument(const std::string& name)
{
    for (const Argument* argument : arguments)
    {
        if (argument->name == name)
        {
            used.insert(argument);

            return argument;
        }
    }

    return nullptr;
}

void ArgumentList::addDefault(const std::string& name, const SharedToken& value)
{
    const Argument* argument = new Argument(location, name, value);

    arguments.push_back(argument);

    used.insert(argument);
}

void ArgumentList::check() const
{
    for (const Argument* argument : arguments)
    {
        if (!used.count(argument))
        {
            throw OrganicParseException("Invalid input name \"" + argument->name + "\" for function \"" + name + "\".", argument->location);
        }
    }
}

List::List(const SourceLocation& location, const std::vector<const Token*>& values) :
    Token(location), values(values) {}

List::~List()
{
    for (const Token* value : values)
    {
        delete value;
    }
}

const SharedType List::type() const
{
    return SharedType(new ListType(values[0]->type()));
}

void List::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* List::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

ParenthesizedExpression::ParenthesizedExpression(const SourceLocation& location, const Token* value) :
    Token(location), value(value) {}

ParenthesizedExpression::~ParenthesizedExpression()
{
    delete value;
}

const SharedType ParenthesizedExpression::type() const
{
    return value->type();
}

void ParenthesizedExpression::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* ParenthesizedExpression::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Negate::Negate(const SourceLocation& location, const Token* value) :
    Token(location, new NumberType()), value(value) {}

Negate::~Negate()
{
    delete value;
}

void Negate::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Negate::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Call::Call(const SourceLocation& location, ArgumentList* arguments, const Type* type) :
    Token(location, type), arguments(arguments) {}

Call::~Call()
{
    delete arguments;
}

const SharedType Call::argumentType(const std::string& name) const
{
    return arguments->findArgument(name)->value->type();
}

Time::Time(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Time::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Time::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Hold::Hold(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments) {}

const SharedType Hold::type() const
{
    return argumentType("value");
}

void Hold::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Hold::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

LFO::LFO(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void LFO::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* LFO::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Sweep::Sweep(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Sweep::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Sweep::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Sequence::Sequence(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments) {}

const SharedType Sequence::type() const
{
    return ((const ListType*)argumentType("values").get())->subType;
}

void Sequence::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Sequence::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Envelope::Envelope(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Envelope::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Envelope::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Repeat::Repeat(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

const SharedType Repeat::type() const
{
    return argumentType("value");
}

void Repeat::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Repeat::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Random::Random(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Random::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Random::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Limit::Limit(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Limit::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Limit::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Trigger::Trigger(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments) {}

const SharedType Trigger::type() const
{
    return argumentType("value");
}

void Trigger::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Trigger::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

If::If(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments) {}

const SharedType If::type() const
{
    return argumentType("is-true");
}

void If::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* If::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Not::Not(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new BooleanType()) {}

void Not::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Not::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

All::All(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new BooleanType()) {}

void All::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* All::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Any::Any(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new BooleanType()) {}

void Any::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Any::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

None::None(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new BooleanType()) {}

void None::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* None::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Min::Min(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Min::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Min::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Max::Max(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Max::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Max::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Round::Round(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Round::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Round::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Absolute::Absolute(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Absolute::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Absolute::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Modulo::Modulo(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Modulo::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Modulo::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Logarithm::Logarithm(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Logarithm::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Logarithm::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Amplitude::Amplitude(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new NumberType()) {}

void Amplitude::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Amplitude::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Map::Map(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments) {}

const SharedType Map::type() const
{
    return SharedType(new ListType(argumentType("template")));
}

void Map::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Map::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

AudioSource::AudioSource(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new AudioSourceType()) {}

Sine::Sine(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Sine::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Sine::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Square::Square(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Square::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Square::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Triangle::Triangle(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Triangle::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Triangle::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Saw::Saw(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Saw::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Saw::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Oscillator::Oscillator(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Oscillator::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Oscillator::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Noise::Noise(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Noise::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Noise::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Sample::Sample(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Sample::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Sample::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Granulate::Granulate(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Granulate::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Granulate::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Input::Input(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Input::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Input::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Group::Group(const SourceLocation& location, ArgumentList* arguments) :
    AudioSource(location, arguments) {}

void Group::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Group::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Effect::Effect(const SourceLocation& location, ArgumentList* arguments) :
    Call(location, arguments, new EffectType()) {}

EffectGroup::EffectGroup(const SourceLocation& location, ArgumentList* arguments) :
    Effect(location, arguments) {}

void EffectGroup::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* EffectGroup::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Delay::Delay(const SourceLocation& location, ArgumentList* arguments) :
    Effect(location, arguments) {}

void Delay::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Delay::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Comb::Comb(const SourceLocation& location, ArgumentList* arguments) :
    Effect(location, arguments) {}

void Comb::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Comb::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

AllPass::AllPass(const SourceLocation& location, ArgumentList* arguments) :
    Effect(location, arguments) {}

void AllPass::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* AllPass::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

LowPass::LowPass(const SourceLocation& location, ArgumentList* arguments) :
    Effect(location, arguments) {}

void LowPass::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* LowPass::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Reverb::Reverb(const SourceLocation& location, ArgumentList* arguments) :
    Effect(location, arguments) {}

void Reverb::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Reverb::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Decimate::Decimate(const SourceLocation& location, ArgumentList* arguments) :
    Effect(location, arguments) {}

void Decimate::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Decimate::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Distort::Distort(const SourceLocation& location, ArgumentList* arguments) :
    Effect(location, arguments) {}

void Distort::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* Distort::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

CallUser::CallUser(const SourceLocation& location, ArgumentList* arguments, const FunctionDef* function) :
    Call(location, arguments), function(function) {}

const SharedType CallUser::type() const
{
    return function->returnType();
}

void CallUser::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::ValueObject* CallUser::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

CallAlias::CallAlias(const Token* a, const Token* b, const std::string& op, const Type* type) :
    Call(SourceLocation(a->source(), a->start(), b->end()), new ArgumentList(location, { new Argument(a->location, "a", SharedToken(a)), new Argument(b->location, "b", SharedToken(b)) }, op), type), op(op) {}

void CallAlias::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

AddAlias::AddAlias(const Token* a, const Token* b) :
    CallAlias(a, b, "+", new NumberType()) {}

Engine::ValueObject* AddAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

SubtractAlias::SubtractAlias(const Token* a, const Token* b) :
    CallAlias(a, b, "-", new NumberType()) {}

Engine::ValueObject* SubtractAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

MultiplyAlias::MultiplyAlias(const Token* a, const Token* b) :
    CallAlias(a, b, "*", new NumberType()) {}

Engine::ValueObject* MultiplyAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

DivideAlias::DivideAlias(const Token* a, const Token* b) :
    CallAlias(a, b, "/", new NumberType()) {}

Engine::ValueObject* DivideAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

PowerAlias::PowerAlias(const Token* a, const Token* b) :
    CallAlias(a, b, "^", new NumberType()) {}

Engine::ValueObject* PowerAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

EqualAlias::EqualAlias(const Token* a, const Token* b) :
    CallAlias(a, b, "==", new BooleanType()) {}

Engine::ValueObject* EqualAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

LessAlias::LessAlias(const Token* a, const Token* b) :
    CallAlias(a, b, "<", new BooleanType()) {}

Engine::ValueObject* LessAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

GreaterAlias::GreaterAlias(const Token* a, const Token* b) :
    CallAlias(a, b, ">", new BooleanType()) {}

Engine::ValueObject* GreaterAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

LessEqualAlias::LessEqualAlias(const Token* a, const Token* b) :
    CallAlias(a, b, "<=", new BooleanType()) {}

Engine::ValueObject* LessEqualAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

GreaterEqualAlias::GreaterEqualAlias(const Token* a, const Token* b) :
    CallAlias(a, b, ">=", new BooleanType()) {}

Engine::ValueObject* GreaterEqualAlias::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}

Program::Program(const SourceLocation& location, const std::vector<const Token*>& instructions) :
    Token(location), instructions(instructions) {}

Program::~Program()
{
    for (const Token* instruction : instructions)
    {
        delete instruction;
    }
}

void Program::resolveTypes(TypeResolver* visitor) const
{
    visitor->resolveTypes(this);
}

Engine::Program* Program::transform(TokenTransformer* visitor) const
{
    return visitor->transform(this);
}
