#pragma once

#include <zXml/zXml.h>
#include <zToolsO/CSProException.h>
#include <pugixml/pugixml.hpp>

class XmlNode;
class XmlNodeSet;


// --------------------------------------------------------------------------
// XmlException
//
// All exceptions thrown by these classes are thrown as XmlException.
// --------------------------------------------------------------------------

class XmlException : public CSProException
{
public:
    using CSProException::CSProException;
};



// --------------------------------------------------------------------------
// XmlReader
// --------------------------------------------------------------------------

class ZXML_API XmlReader
{
private:
    XmlReader(std::unique_ptr<pugi::xml_document> xml_document);

public:
    static XmlReader FromFile(cs::string_sz file_path);
    static XmlReader FromString(cs::string_sz xml);

    XmlNode SelectNode(cs::string_sz query) const;
    XmlNodeSet SelectNodes(cs::string_sz query) const;

private:
    std::unique_ptr<pugi::xml_document> m_xmlDocument;
};



// --------------------------------------------------------------------------
// XmlNode
// --------------------------------------------------------------------------

class ZXML_API XmlNode
{
    friend class XmlNodeSetIterator;
    friend class XmlReader;

private:
    XmlNode(pugi::xpath_node xml_node);

public:
    // Returns the node and its subtree.
    std::string GetNodeAsText() const;

    // Returns the node's name (or "" if the node is empty or if it has no name).
    const char* GetName() const;

    // Returns whether there is an attribute with the specified name.
    bool HasAttribute(cs::string_sz name) const;

    // Returns the value of the attribute with the specified name.
    template<typename T>
    T GetAttribute(cs::string_sz name) const;

    // Returns the value of the attribute with the specified name, or the default value if not defined.
    template<typename T, typename DT>
    T GetAttributeOrDefault(cs::string_sz name, DT&& default_value) const;

    // Returns the value of the attribute with the specified name, or std::nullopt if not defined.
    template<typename T>
    std::optional<T> GetOptionalAttribute(cs::string_sz name) const;

    // Returns the value of this node's child value (i.e., "value of the first child node of type PCDATA/CDATA").
    template<typename T>
    T GetChildValue() const;

    // Returns the value of the child node with the specified name.
    template<typename T>
    T GetChildValue(cs::string_sz name) const;

    // Returns whether there is a node that can be selected upon evaluating the XPath query.
    bool HasNode(cs::string_sz name) const;

    // Returns the first node selected by evaluating the XPath query.
    XmlNode SelectNode(cs::string_sz query) const;

    // Executes the callback function for each of the node's children.
    void ForeachChildNode(const std::function<void(const XmlNode& child_node)>& callback_function) const;

private:
    template<typename T>
    static T ProcessValue(const char* value);

private:
    pugi::xpath_node m_xmlNode;
};



// --------------------------------------------------------------------------
// XmlNodeSetIterator
// --------------------------------------------------------------------------

class ZXML_API XmlNodeSetIterator
{
    friend class XmlNodeSet;

private:
    XmlNodeSetIterator(pugi::xpath_node_set::const_iterator itr);

public:
    XmlNodeSetIterator& operator++();
    bool operator!=(const XmlNodeSetIterator& rhs) const;

    const XmlNode& operator*() const;
    const XmlNode* operator->() const;

private:
    pugi::xpath_node_set::const_iterator m_itr;
    mutable std::unique_ptr<XmlNode> m_node;
};



// --------------------------------------------------------------------------
// XmlNodeSet
// --------------------------------------------------------------------------

class ZXML_API XmlNodeSet
{
    friend class XmlReader;

private:
    XmlNodeSet(pugi::xpath_node_set xml_node_set);

public:
    XmlNodeSetIterator begin() const;
    XmlNodeSetIterator end() const;

private:
    pugi::xpath_node_set m_xmlNodeSet;
};



// --------------------------------------------------------------------------
// inline implementations
// --------------------------------------------------------------------------

template<typename T, typename DT>
T XmlNode::GetAttributeOrDefault(const cs::string_sz name, DT&& default_value) const
{
    if( HasAttribute(name) )
        return GetAttribute<T>(name);

    return T(std::forward<DT>(default_value));
}
