#pragma once

#include <RtypesCore.h>
#include <TDirectory.h>
#include <TFile.h>
#include <TH1.h>
#include <TH2.h>

#include <map>
#include <memory>
#include <string>

class HistWriter
{
  public:
    explicit HistWriter(const std::string& file_path)
        : file_{ TFile(file_path.c_str(), "RECREATE") }
    {
        TH1::AddDirectory(kFALSE);
    }

    ~HistWriter();

    void add(const std::string& name, const std::string& title, int bins, double lo, double hi);
    void fill(const std::string& name, float value);

    // [[nodiscard]] auto operator[](const std::string& name) -> TH1F& { return get(name); }

    void add(const std::string& name,
             const std::string& title,
             int xbins,
             double xlo,
             double xhi,
             int ybins,
             double ylo,
             double yhi);
    void fill(const std::string& name, float x_val, float y_val);

  private:
    std::map<std::string, std::unique_ptr<TH1F>> hists_;
    std::map<std::string, std::unique_ptr<TH2F>> hists2_;
    TFile file_;
    auto get(const std::string& name) -> TH1F&;
    auto get2(const std::string& name) -> TH2F&;
};
