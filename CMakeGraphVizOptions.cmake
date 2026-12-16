# CMakeGraphVizOptions.cmake

# 1. Visual
set(GRAPHVIZ_GRAPH_HEADER "node [fontsize=11, fontname=\"Helvetica\"]; graph [rankdir=LR, overlap=false, splines=true];")
#set(GRAPHVIZ_GRAPH_HEADER "concentrate=true;\nnodesep=0.45;\nranksep=0.55;\nnode [fontname=\"Arial\", fontsize=12];\n")

# 2. Target filter (Regex)
set(GRAPHVIZ_IGNORE_TARGETS
    ".*test.*"     
    ".*unity.*"     
    ".*cmock.*"     
    ".*ceedling.*"  
    "flash"         
    "size"
    "clean"
    "docs"
)

# 3. Display libs
set(GRAPHVIZ_EXECUTABLES TRUE)
set(GRAPHVIZ_STATIC_LIBS TRUE)
set(GRAPHVIZ_OBJECT_LIBS TRUE)      
set(GRAPHVIZ_INTERFACE_LIBS TRUE)   
set(GRAPHVIZ_EXTERNAL_LIBS TRUE)   
set(GRAPHVIZ_SHARED_LIBS FALSE)     
set(GRAPHVIZ_MODULE_LIBS FALSE)      
set(GRAPHVIZ_UNKNOWN_LIBS FALSE)    
set(GRAPHVIZ_CUSTOM_TARGETS FALSE)  

# 4. Output optimization
set(GRAPHVIZ_GENERATE_PER_TARGET FALSE)
set(GRAPHVIZ_GENERATE_DEPENDERS FALSE)