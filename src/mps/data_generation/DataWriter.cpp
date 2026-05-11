#include "DataWriter.hpp"

#include "mps/data/EventData.hpp"
#include <ROOT/RNTupleModel.hxx>
#include <ROOT/RNTupleWriter.hxx>
#include <cstddef>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace mps
{
    DataWriter::DataWriter(DataWriter&&) noexcept = default;
    DataWriter& DataWriter::operator=(DataWriter&&) noexcept = default;
    DataWriter::~DataWriter() = default;

    DataWriter::DataWriter(std::string_view file_path, size_t num_datapoints)
    {
        model_ = ROOT::RNTupleModel::Create();
        data_ = model_->MakeField<Data>("Events");
        writer_ = ROOT::RNTupleWriter::Recreate(std::move(model_), "data", file_path);

        data_->x.reserve(num_datapoints);
        data_->y.reserve(num_datapoints);
    }

    void DataWriter::write() { writer_->Fill(); }

    auto DataWriter::get_event_ptr() -> Data&
    {
        if (data_ == nullptr)
        {
            throw std::runtime_error("Failed to retrieve Data. Pointer is null");
        };
        return *data_.get();
    };
} // namespace mps
