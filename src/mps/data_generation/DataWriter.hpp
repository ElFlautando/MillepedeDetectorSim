#pragma once

#include "mps/json/ConfigStructure.hpp"
#include "mps/json/JsonIO.hpp"
#include <cstddef>
#include <memory>
#include <string_view>

constexpr auto DEFAULT_FILE_PATH = "data.root";

namespace ROOT
{
    class RNTupleModel;
    class RNTupleWriter;
} // namespace ROOT

namespace mps
{
    struct Data;
    struct DetectorDescription;
    class DataWriter
    {
      public:
        DataWriter()
            : DataWriter(DEFAULT_FILE_PATH, 0)
        {
        }

        DataWriter(std::string_view file_path, size_t num_datapoints);

        DataWriter(const DataWriter&) = delete;
        DataWriter(DataWriter&&) noexcept;
        DataWriter& operator=(const DataWriter&) = delete;
        DataWriter& operator=(DataWriter&&) noexcept;
        ~DataWriter();

        void write();

        auto get_event_ptr() -> Data&;

      private:
        std::unique_ptr<ROOT::RNTupleModel> model_;
        std::unique_ptr<ROOT::RNTupleWriter> writer_;
        std::shared_ptr<Data> data_;
    };
} // namespace mps
