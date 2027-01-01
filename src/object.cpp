#include "object.h"

using namespace Engine;

void Defaults::deinit()
{
    for (const std::pair<std::type_index, ValueObject*>& pair : objects)
    {
        delete pair.second;
    }

    objects.clear();
}

ValueObject::ValueObject() :
    utils(Utils::get()) {}

ValueObject::~ValueObject() {}

ValueObject* ValueObject::clone() const
{
    return new ValueObject();
}

void ValueObject::start(double time)
{
    if (!enabled)
    {
        startTime = time;
        repeatTime = time;

        enabled = true;

        init();
    }
}

void ValueObject::repeat(double time)
{
    repeatTime = time;

    reinit();
}

void ValueObject::stop(const double time)
{
    if (enabled)
    {
        stopTime = time;
        enabled = false;
    }
}

void ValueObject::update()
{
    if (lastUpdate != utils->time)
    {
        lastUpdate = utils->time;

        compute();
    }
}

double ValueObject::getValue() const
{
    return 0;
}

ValueObject* ValueObject::getLeaf()
{
    if (!enabled)
    {
        return nullptr;
    }

    return this;
}

void ValueObject::getLeaves(std::unordered_set<ValueObject*>& leaves)
{
    leaves.insert(this);
}

void ValueObject::init() {}
void ValueObject::reinit() {}
void ValueObject::compute() {}

String::String(const std::string& value) :
    value(value) {}

String::String() :
    value("") {}


ValueObject* String::clone() const
{
    return new String(value);
}

List::List(const std::vector<ValueObject*>& objects) :
    objects(objects) {}

List::~List()
{
    for (const ValueObject* object : objects)
    {
        delete object;
    }
}

ValueObject* List::clone() const
{
    std::vector<ValueObject*> cloned;

    for (const ValueObject* object : objects)
    {
        cloned.push_back(object->clone());
    }

    return new List(cloned);
}

void List::getLeaves(std::unordered_set<ValueObject*>& leaves)
{
    for (ValueObject* object : objects)
    {
        object->getLeaves(leaves);
    }
}

MultiList::MultiList(ValueObject* object) :
    object(object) {}

MultiList::~MultiList()
{
    delete object;
}

ValueObject* MultiList::clone() const
{
    return new MultiList(object->clone());
}

ValueObject* MultiList::getLeaf()
{
    return object->getLeaf();
}

void MultiList::getLeaves(std::unordered_set<ValueObject*>& leaves)
{
    object->getLeaves(leaves);
}

void MultiList::init()
{
    object->start(startTime);

    currentList = object->getLeafAs<List>();

    for (ValueObject* object : currentList->objects)
    {
        object->start(startTime);
    }
}

void MultiList::compute()
{
    object->update();

    List* list = object->getLeafAs<List>();

    if (list != currentList)
    {
        for (ValueObject* object : list->objects)
        {
            object->start(list->getStartTime());
        }

        currentList = list;
    }

    for (ValueObject* object : currentList->objects)
    {
        object->update();
    }
}

Variable::Variable(ValueObject* value) :
    value(value) {}

ValueObject* Variable::clone() const
{
    return new Variable(value);
}

double Variable::getValue() const
{
    if (!enabled)
    {
        return 0;
    }

    return value->getValue();
}

ValueObject* Variable::getLeaf()
{
    if (!enabled)
    {
        return nullptr;
    }

    return value->getLeaf();
}

void Variable::getLeaves(std::unordered_set<ValueObject*>& leaves)
{
    value->getLeaves(leaves);
}

void Variable::init()
{
    value->start(startTime);
}

void Variable::compute()
{
    value->update();

    if (!value->enabled)
    {
        stop(value->getStopTime());
    }
}

Input::Input(ValueObject* value, InputMap* inputs) :
    Variable(value), inputs(inputs) {}

ValueObject* Input::clone() const
{
    return inputs->cloneInput(value);
}

InputMap::~InputMap()
{
    for (const ValueObject* value : values)
    {
        delete value;
    }
}

InputMap* InputMap::clone()
{
    clonedMap = new InputMap();

    for (const ValueObject* value : values)
    {
        clonedValues[value] = value->clone();
    }

    return clonedMap;
}

Input* InputMap::addInput(ValueObject* value)
{
    values.insert(value);

    return new Input(value, this);
}

Input* InputMap::cloneInput(ValueObject* value)
{
    if (clonedValues.count(value))
    {
        return clonedMap->addInput(clonedValues.at(value));
    }

    return new Input(value, this);
}

void InputMap::resetCloned()
{
    clonedValues.clear();
}

Call::Call(InputMap* inputs, ValueObject* value) :
    inputs(inputs), value(value) {}

Call::~Call()
{
    delete inputs;
    delete value;
}

ValueObject* Call::clone() const
{
    InputMap* clonedMap = inputs->clone();

    ValueObject* clonedValue = value->clone();

    inputs->resetCloned();

    return new Call(clonedMap, clonedValue);
}

double Call::getValue() const
{
    return value->getValue();
}

ValueObject* Call::getLeaf()
{
    return value->getLeaf();
}

void Call::getLeaves(std::unordered_set<ValueObject*>& leaves)
{
    value->getLeaves(leaves);
}

void Call::init()
{
    value->start(startTime);
}

void Call::compute()
{
    value->update();

    if (!value->enabled)
    {
        stop(value->getStopTime());
    }
}

Fillable::Fillable(ValueObject* value, FillableMap* inputs) :
    Variable(value), inputs(inputs) {}

ValueObject* Fillable::clone() const
{
    return inputs->cloneInput(this);
}

void Fillable::setValue(ValueObject* value)
{
    this->value = value;
}

FillableMap* FillableMap::clone()
{
    FillableMap* clonedMap = new FillableMap();

    clonedFillables.clear();

    for (const std::pair<std::string, std::vector<Fillable*>>& pair : fillables)
    {
        for (const Fillable* fillable : pair.second)
        {
            clonedFillables[fillable] = clonedMap->addInput(pair.first);
        }
    }

    return clonedMap;
}

Fillable* FillableMap::addInput(const std::string& input)
{
    Fillable* fillable = new Fillable(Defaults::get<ValueObject>(), this);

    fillables[input].push_back(fillable);

    return fillable;
}

Fillable* FillableMap::cloneInput(const Fillable* fillable) const
{
    return clonedFillables.at(fillable);
}

void FillableMap::setInput(const std::string& input, ValueObject* value)
{
    if (!fillables.count(input))
    {
        return;
    }

    for (Fillable* fillable : fillables.at(input))
    {
        fillable->setValue(value);
    }
}

Lambda::Lambda(FillableMap* inputs, ValueObject* value) :
    inputs(inputs), value(value) {}

Lambda::~Lambda()
{
    delete inputs;
    delete value;
}

ValueObject* Lambda::clone() const
{
    FillableMap* cloned = inputs->clone();

    return new Lambda(cloned, value->clone());
}

double Lambda::getValue() const
{
    if (!enabled)
    {
        return 0;
    }

    return value->getValue();
}

ValueObject* Lambda::getLeaf()
{
    return value->getLeaf();
}

void Lambda::getLeaves(std::unordered_set<ValueObject*>& leaves)
{
    value->getLeaves(leaves);
}

void Lambda::setInput(const std::string& name, ValueObject* value)
{
    inputs->setInput(name, value);
}

void Lambda::init()
{
    value->start(startTime);
}

void Lambda::compute()
{
    value->update();

    if (!value->enabled)
    {
        stop(value->getStopTime());
    }
}
