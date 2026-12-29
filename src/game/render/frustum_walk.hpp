#pragma once
#include "cull_queries.hpp"
#include "camera_geometry.hpp"
#include <initializer_list>

namespace engine::graphics {
template<class Emit>
void Visit_Frustum(Cull_Query_Node& node,const void* planes,std::uint32_t mask,bool inside,const Emit& emit){
 if(!node.Embedded)for(auto offset:{0x50,0x70,0xa0,0xc0})Prefetch_Spatial_NTA(reinterpret_cast<const std::byte*>(&node)+offset);
 if(node.Entries.First==node.Entries.Last&&!node.Left&&!node.Right)return;
 const auto classification=inside?2:Classify_Frustum_Box(planes,&node,&mask);
 if(classification==1)return;
 if(classification==2){
  for(auto** it=node.Entries.First;it!=node.Entries.Last;++it)emit(*it);
 }else{
  for(auto** it=node.Entries.First;it!=node.Entries.Last;++it){
   auto* entry=*it;
   if(it+1!=node.Entries.Last)Prefetch_Spatial_NTA(it[1]->Bounds);
   auto local=mask;
   if(Classify_Frustum_Box(planes,entry->Bounds,&local)!=1)emit(entry);
  }
 }
 if(node.Left)Visit_Frustum(*node.Left,planes,mask,classification==2,emit);
 if(node.Right)Visit_Frustum(*node.Right,planes,mask,classification==2,emit);
}
}
