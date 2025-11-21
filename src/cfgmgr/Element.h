#ifndef ELEMENT_H
#define ELEMENT_H

#include <string>
#include <vector>
#include "document.h"

using namespace rapidjson;
using namespace std;

class Element
{
public:
	Element(Document& doc);
	virtual ~Element();

	virtual void     FromJSON() = 0;
	virtual Value&   ToJSON() = 0;

protected:
	Document&        m_docRef;
	
protected:
	void        FromJsonString(string& data, Value& element, const char *jsonKey);
	void        ToJsonString(string& data, Value& element, const char *jsonKey);
	
	void        FromJsonStringArray(vector<string>& data, Value& element, const char *jsonKey);
	void        ToJsonStringArray(vector<string>& data, Value& element, const char *jsonKey);
	
	template<typename T>
	void        FromJsonValue(T& data, Value& element, const char *jsonKey);
	template<typename T>
	void        ToJsonValue(T data, Value& element, const char *jsonKey);

	template<typename T>
	void        FromJsonValueArray(T* data, uint32_t count, Value& element, const char *jsonKey);
	template<typename T>
	void        ToJsonValueArray(T* data, uint32_t count, Value& element, const char *jsonKey);
	
	// [todo] consider serialization for object array type if needed...
	// void        FromJsonObjectArray(...);
	// void        ToJsonObjectArray(...);
};


template<typename T>
void Element::FromJsonValue(T& data, Value& element, const char *jsonKey)
{
	if (element.HasMember(jsonKey))
	{
		Value& val = element[jsonKey];
		if      (std::is_same<T, bool>::value     && val.IsBool()  ) data = val.GetBool();
		else if (std::is_same<T, int32_t>::value  && val.IsInt()   ) data = val.GetInt();
		else if (std::is_same<T, uint32_t>::value && val.IsUint()  ) data = val.GetUint();
		else if (std::is_same<T, int64_t>::value  && val.IsInt64() ) data = val.GetInt64();
		else if (std::is_same<T, uint64_t>::value && val.IsUint64()) data = val.GetUint64();
		else if (std::is_same<T, float>::value    && val.IsFloat() ) data = val.GetFloat();
		else if (std::is_same<T, double>::value   && val.IsDouble()) data = val.GetDouble();
	}
}

template<typename T>
void Element::ToJsonValue(T data, Value& element, const char *jsonKey)
{
	if (element.HasMember(jsonKey))
	{
		element[jsonKey].Set(data);
	}
	else
	{
		Value   key, val;
		key.SetString(StringRef(jsonKey, strlen(jsonKey)));
		val.Set(data);
		element.AddMember(key, val, m_docRef.GetAllocator());
	}
}

template<typename T>
void Element::FromJsonValueArray(T* data, uint32_t count, Value& element, const char *jsonKey)
{
	if (element.HasMember(jsonKey))
	{
		if (element[jsonKey].IsArray())
		{
			uint32_t nSize = count;
			Value&   arr = element[jsonKey];
			
			if (arr.Size() < count) nSize = arr.Size();
			
			for (uint32_t i = 0; i < nSize; i++)
			{
				if      (std::is_same<T, bool>::value     && arr[i].IsBool()  ) data[i] = arr[i].GetBool();
				else if (std::is_same<T, int32_t>::value  && arr[i].IsInt()   ) data[i] = arr[i].GetInt();
				else if (std::is_same<T, uint32_t>::value && arr[i].IsUint()  ) data[i] = arr[i].GetUint();
				else if (std::is_same<T, int64_t>::value  && arr[i].IsInt64() ) data[i] = arr[i].GetInt64();
				else if (std::is_same<T, uint64_t>::value && arr[i].IsUint64()) data[i] = arr[i].GetUint64();
				else if (std::is_same<T, float>::value    && arr[i].IsFloat() ) data[i] = arr[i].GetFloat();
				else if (std::is_same<T, double>::value   && arr[i].IsDouble()) data[i] = arr[i].GetDouble();
			}
		}
	}
}

template<typename T>
void Element::ToJsonValueArray(T* data, uint32_t count, Value& element, const char *jsonKey)
{
	if (element.HasMember(jsonKey) == false)
	{
		Value   key, val;
		key.SetString(StringRef(jsonKey, strlen(jsonKey)));
		val.SetArray(); // make an empty array
		for (uint32_t i = 0; i < count; i++)
		{
			val.PushBack(data[i], m_docRef.GetAllocator());
		}
		element.AddMember(key, val, m_docRef.GetAllocator());
		return;
	}
	
	if (element[jsonKey].IsArray())
	{
		Value&   arr = element[jsonKey];
		if (count > arr.Size())
		{
			for (uint32_t i = 0; i < arr.Size(); i++)
			{
				arr[i].Set(data[i]);
			}
			for (uint32_t i = arr.Size(); i < count; i++)
			{
				arr.PushBack(i, m_docRef.GetAllocator()); 
				arr[i].Set(data[i]);
			}
		}
		else
		{
			for (uint32_t i = 0; i < count; i++)
			{
				arr[i].Set(data[i]);
			}
		}
	}
}


#endif // ELEMENT_H
