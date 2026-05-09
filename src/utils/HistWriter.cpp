#include "HistWriter.hpp"

#include <TH1.h>
#include <TH2.h>
#include <memory>
#include <stdexcept>
#include <string>

HistWriter::~HistWriter()
{
    for (auto const& [key, val] : hists_)
    {
        file_.WriteObject(val.get(), key.c_str());
    }
    for (auto const& [key, val] : hists2_)
    {
        file_.WriteObject(val.get(), key.c_str());
    }
};

void HistWriter::add(const std::string& name, const std::string& title, int bins, double range_lo, double range_hi)
{
    hists_[name] = std::make_unique<TH1F>(name.c_str(), title.c_str(), bins, range_lo, range_hi);
}

void HistWriter::fill(const std::string& name, float value) { get(name).Fill(value); }

auto HistWriter::get(const std::string& name) -> TH1F&
{
    auto it = hists_.find(name);
    if (it == hists_.end())
    {
        throw std::out_of_range("Histogram: unknown key '" + name + "'");
    }
    return *it->second;
}

auto HistWriter::get2(const std::string& name) -> TH2F&
{
    auto it = hists2_.find(name);
    if (it == hists2_.end())
    {
        throw std::out_of_range("Histogram: unknown key '" + name + "'");
    }
    return *it->second;
}

void HistWriter::add(const std::string& name,
                     const std::string& title,
                     int xbins,
                     double xlo,
                     double xhi,
                     int ybins,
                     double ylo,
                     double yhi)
{
    hists2_[name] = std::make_unique<TH2F>(name.c_str(), title.c_str(), xbins, xlo, xhi, ybins, ylo, yhi);
}

void HistWriter::fill(const std::string& name, float x_val, float y_val) { get2(name).Fill(x_val, y_val); }
