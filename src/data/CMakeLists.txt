add_library(Data SHARED)

target_sources(Data PUBLIC FILE_SET HEADERS FILES EventData.hpp)

target_link_libraries(Data PRIVATE ROOT::RIO )

root_generate_dictionary(data_dict EventData.hpp MODULE Data LINKDEF DataLinkDef.hpp)

