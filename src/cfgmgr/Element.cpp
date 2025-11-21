#include "Element.h"


Element::Element(Document& doc) : m_docRef(doc)
{
}

Element::~Element()
{
}

void Element::FromJsonString(string& data, Value& element, const char *jsonKey)
{
	if (element.HasMember(jsonKey))
	{
		if (element[jsonKey].IsString())
		{
			data = element[jsonKey].GetString();
		}
	}
}

void Element::ToJsonString(string& data, Value& element, const char *jsonKey)
{
	if (element.HasMember(jsonKey))
	{
		element[jsonKey].SetString(StringRef(data.c_str(), data.size()));
	}
	else
	{
		Value   key, val;
		key.SetString(StringRef(jsonKey, strlen(jsonKey)));
		val.SetString(StringRef(data.c_str(), data.size()));
		element.AddMember(key, val, m_docRef.GetAllocator());
	}
}

void Element::FromJsonStringArray(vector<string>& data, Value& element, const char *jsonKey)
{
	if (element.HasMember(jsonKey))
	{
		if (element[jsonKey].IsArray())
		{
			uint32_t nSize = data.size();
			Value&   arr = element[jsonKey];
			
			if (arr.Size() < nSize) nSize = arr.Size();
			
			for (uint32_t i = 0; i < nSize; i++)
			{
				data[i] = arr[i].GetString();
			}
		}
	}
}

void Element::ToJsonStringArray(vector<string>& data, Value& element, const char *jsonKey)
{
	if (element.HasMember(jsonKey) == false)
	{
		Value   key, val;
		key.SetString(StringRef(jsonKey, strlen(jsonKey)));
		val.SetArray(); // make an empty array
		for (uint32_t i = 0; i < data.size(); i++)
		{
			val.PushBack(StringRef(data[i].c_str(), data[i].size()), m_docRef.GetAllocator());
		}
		element.AddMember(key, val, m_docRef.GetAllocator());
		return;
	}
	
	if (element[jsonKey].IsArray())
	{
		Value&   arr = element[jsonKey];
		if (data.size() > arr.Size())
		{
			for (uint32_t i = 0; i < arr.Size(); i++)
			{
				arr[i].SetString(StringRef(data[i].c_str(), data[i].size()));
			}
			for (uint32_t i = arr.Size(); i < data.size(); i++)
			{
				arr.PushBack(i, m_docRef.GetAllocator()); 
				arr[i].SetString(StringRef(data[i].c_str(), data[i].size()));
			}
		}
		else
		{
			for (uint32_t i = 0; i < data.size(); i++)
			{
				arr[i].SetString(StringRef(data[i].c_str(), data[i].size()));
			}
		}
	}
}
