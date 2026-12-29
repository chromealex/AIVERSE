inline std::filesystem::path studioBuildingRecipeFile(
    const std::filesystem::path& project,const std::string& relative){
    namespace fs=std::filesystem;
    const fs::path root=studioContentRoot(project);
    const fs::path path(relative);
    Json asked=Json::object();asked.set("path",Json::string(path.generic_string()));
    fledge::buildingStep("recipe_path",asked);
    auto resolved=root;
    std::error_code ec;
    for(const auto& segment:path){
        resolved/=segment;
        const auto status=fs::symlink_status(resolved,ec);
        if(ec||fs::is_symlink(status))
            throw std::runtime_error("Building recipe source unavailable or symbolic link");
    }
    if(!fs::is_regular_file(resolved,ec)||ec||
       fs::file_size(resolved,ec)>256u*1024u||ec)
        throw std::runtime_error("Invalid generated recipe file");
    return resolved;
}


