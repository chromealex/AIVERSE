inline std::filesystem::path studioBuildingRecipeFile(
    const std::filesystem::path& project,const std::string& relative){
    namespace fs=std::filesystem;
    const fs::path root=studioContentRoot(project);
    const fs::path path(relative);
    if(relative.size()>240||path.is_absolute()||path.has_root_path())
        throw std::runtime_error("Building recipe path outside project Assets");
    const auto it=path.begin();
    if(it==path.end()||it->string()!="GeneratedBuildings")
        throw std::runtime_error("Building recipe must belong to GeneratedBuildings");
    auto part=it;++part;
    if(part==path.end()||++part!=path.end())
        throw std::runtime_error("Building recipe must be directly in GeneratedBuildings");
    const std::string filename=path.filename().string();
    constexpr const char* suffix=".glb.recipe.json";
    if(filename.size()<=std::char_traits<char>::length(suffix)||
       filename.substr(filename.size()-std::char_traits<char>::length(suffix))!=suffix)
        throw std::runtime_error("Expected a generated .glb.recipe.json file");
    for(const auto& segment:path)
        if(segment==".."||segment=="."||segment.empty())
            throw std::runtime_error("Invalid building recipe path components");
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


