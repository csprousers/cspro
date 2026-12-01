#pragma once

#include <zLogicO/Symbol.h>

class CEngineArea;
class CEngineDriver;
class CIntDriver;
struct EngineData;
class Frequency;
class FrequencyPrinter;
class FrequencyPrinterOptions;
class EngineFrequencyEntry;
class EngineFrequencyApplicabilityEvaluator;
class PFF;


class FrequencyDriver
{
public:
    // TEMP_VIRTUAL is used to mark some methods as virtual so that they are accessible
    // from the zEngineO project, not because they will be overridden
#define TEMP_VIRTUAL virtual

    FrequencyDriver(CIntDriver& interpreter);
    virtual ~FrequencyDriver();

    static std::unique_ptr<FrequencyPrinter> CreateFrequencyPrinter(const std::string& file_path, const PFF& pff);
    std::unique_ptr<FrequencyPrinter> CreateFrequencyPrinter(const std::string& file_path);

    std::shared_ptr<FrequencyPrinter> GetDefaultFrequencyPrinter();

    TEMP_VIRTUAL void ResetFrequency(size_t frequency_index, int heading_expressions_list_node_index);

    void ClearFrequencyTallies(size_t frequency_index);

    double TallyFrequency(size_t frequency_index, int weight_expression);

    void PrintFrequencies(size_t frequency_index, FrequencyPrinter& frequency_printer,
                          const std::string& frequency_name, const FrequencyPrinterOptions& frequency_printer_options);

    TEMP_VIRTUAL double GetSingleFrequencyCounterCount(int var_node_index);
    TEMP_VIRTUAL void SetSingleFrequencyCounterCount(int var_node_index, double count);
    TEMP_VIRTUAL double ModifySingleFrequencyCounterCount(int var_node_index, const std::function<void(double&)>& modify_count_function);

    TEMP_VIRTUAL void CloneFrequencyInInitialState(NamedFrequency& cloned_named_frequency, size_t source_frequency_index);

    TEMP_VIRTUAL void WriteJsonMetadata_subclass(const NamedFrequency& named_frequency, JsonWriter& json_writer) const;
    TEMP_VIRTUAL void WriteValueToJson(const NamedFrequency& named_frequency, JsonWriter& json_writer);

private:
    const Logic::SymbolTable& GetSymbolTable() const { return m_symbolTable; }

    void CreateEngineFrequencyEntries(const Frequency& frequency);

    template<typename GetCallback, typename SetCallback>
    void UseSingleFrequencyCounterForGettingAndSetting(int var_node_index, GetCallback get_callback, SetCallback set_callback);

private:
    CEngineArea* m_pEngineArea;
    CEngineDriver* m_pEngineDriver;
    CIntDriver* m_pIntDriver;
    EngineData* m_engineData;
    const Logic::SymbolTable& m_symbolTable;

    std::shared_ptr<FrequencyPrinter> m_frequencyPrinter;

    std::vector<std::vector<std::shared_ptr<EngineFrequencyEntry>>> m_engineFrequencyEntries;
    std::vector<std::vector<std::shared_ptr<EngineFrequencyApplicabilityEvaluator>>> m_engineFrequencyApplicabilityEvaluators;
};
