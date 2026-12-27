#pragma once

#include <stddef.h>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "utils.h"

namespace Engine {

struct ValueObject;

struct Defaults
{
    static void deinit();

    template <typename T> static inline T* get()
    {
        const std::type_index index = std::type_index(typeid(T));

        if (!objects.count(index))
        {
            objects[index] = new T();
        }

        return static_cast<T*>(objects[index]);
    }

private:
    static inline std::unordered_map<std::type_index, ValueObject*> objects;

};

struct ValueObject
{
    ValueObject();

    virtual ~ValueObject();

    virtual ValueObject* clone() const;

    template <typename T> inline T* cloneAs()
    {
        return static_cast<T*>(clone());
    }

    void start(const double time);
    void repeat(const double time);
    void stop(const double time);
    void update();

    inline double getStartTime() const
    {
        return startTime;
    }

    inline double getStopTime() const
    {
        return stopTime;
    }

    virtual double getValue() const;

    virtual ValueObject* getLeaf();

    template <typename T> inline T* getLeafAs()
    {
        if (ValueObject* leaf = getLeaf())
        {
            return static_cast<T*>(leaf);
        }

        return Defaults::get<T>();
    }

    virtual void getLeaves(std::unordered_set<ValueObject*>& leaves);

    bool enabled = false;

protected:
    virtual void init();
    virtual void reinit();
    virtual void compute();

    Utils* utils;

    double startTime = 0;
    double repeatTime = 0;
    double stopTime = 0;

private:
    double lastUpdate = -1;

};

struct String : public ValueObject
{
    String(const std::string& value);
    String();

    ValueObject* clone() const override;

    const std::string value;
};

struct List : public ValueObject
{
    List(const std::vector<ValueObject*>& objects = {});
    ~List();

    ValueObject* clone() const override;

    void getLeaves(std::unordered_set<ValueObject*>& leaves) override;

    const std::vector<ValueObject*> objects;
};

struct MultiList : public ValueObject
{
    MultiList(ValueObject* object);
    ~MultiList();

    ValueObject* clone() const override;

    ValueObject* getLeaf() override;

    void getLeaves(std::unordered_set<ValueObject*>& leaves) override;

protected:
    void init() override;
    void compute() override;

private:
    ValueObject* object;

    List* currentList = nullptr;

};

struct Variable : public ValueObject
{
    Variable(ValueObject* value);

    ValueObject* clone() const override;

    double getValue() const override;

    ValueObject* getLeaf() override;

    void getLeaves(std::unordered_set<ValueObject*>& leaves) override;

protected:
    void init() override;
    void compute() override;

    ValueObject* value;

};

struct InputMap;

struct Input : public Variable
{
    Input(ValueObject* value, InputMap* inputs);

    ValueObject* clone() const override;

private:
    InputMap* inputs;

};

struct InputMap
{
    ~InputMap();

    InputMap* clone();

    Input* addInput(ValueObject* value);
    Input* cloneInput(ValueObject* value);

    void resetCloned();

private:
    std::unordered_set<ValueObject*> values;

    InputMap* clonedMap;

    std::unordered_map<const ValueObject*, ValueObject*> clonedValues;

};

struct Call : public ValueObject
{
    Call(InputMap* inputs, ValueObject* value);
    ~Call();

    ValueObject* clone() const override;

    double getValue() const override;

    ValueObject* getLeaf() override;

    void getLeaves(std::unordered_set<ValueObject*>& leaves) override;

protected:
    void init() override;
    void compute() override;

private:
    InputMap* inputs;

    ValueObject* value;

};

struct FillableMap;

struct Fillable : public Variable
{
    Fillable(ValueObject* value, FillableMap* inputs);

    ValueObject* clone() const override;

    void setValue(ValueObject* value);

private:
    FillableMap* inputs;

};

struct FillableMap
{
    FillableMap* clone();

    Fillable* addInput(const std::string& input);
    Fillable* cloneInput(const Fillable* fillable) const;

    void setInput(const std::string& input, ValueObject* value);

private:
    std::unordered_map<std::string, std::vector<Fillable*>> fillables;

    std::unordered_map<const Fillable*, Fillable*> clonedFillables;

};

struct Lambda : public ValueObject
{
    Lambda(FillableMap* inputs, ValueObject* value);
    ~Lambda();

    ValueObject* clone() const override;

    double getValue() const override;

    ValueObject* getLeaf() override;

    void getLeaves(std::unordered_set<ValueObject*>& leaves) override;

    void setInput(const std::string& name, ValueObject* value);

protected:
    void init() override;
    void compute() override;

private:
    FillableMap* inputs;

    ValueObject* value;

};

}
