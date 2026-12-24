#include "dialog_styles.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace engine::ui {
namespace {
std::int64_t Style_Id_Hash(std::uint32_t key){
 const std::uint32_t x=(key^0xdeadbeefu)&0x7fffffffu;
 auto value=static_cast<std::int32_t>((x%127773u)*16807u-(x/127773u)*2836u);
 if(value<0)value=static_cast<std::int32_t>(static_cast<std::uint32_t>(value)+0x7fffffffu);
 return value;
}
Dialog_Name_Style* Find_Style_Name(foundation::String_Hash_View* table,const void* key){
 const auto hash=Name_Hash_Schrage(0,static_cast<const std::string*>(key));
 foundation::String_Hash_Position result;
 leaf::Find_String_Hash_Position_KO(table,&result,key,hash);
 return reinterpret_cast<Dialog_Name_Style*>(result.Found?result.Found:table->Head);
}
}
}
namespace leaf {
void* Find_Override_Record_KW(void* self, std::uint32_t id, const void* name, std::int32_t index) {
    auto* p = static_cast<engine::ui::Dialog_Style_View*>(self);
    auto* named = engine::ui::Find_Style_Name(&p->Names, name);
    if (&named->Node != p->Names.Head) return &named->Value;
    const auto bucket = p->Ids.Buckets[p->Ids.Mask & engine::ui::Style_Id_Hash(id)];
    auto* node = static_cast<engine::ui::Dialog_Id_Styles*>(bucket.Last);
    auto* head = static_cast<engine::ui::Dialog_Id_Styles*>(p->Ids.Head);
    if (node != head) {
        while (node->Key > static_cast<std::int32_t>(id)) {
            if (node == bucket.First) return p->Defaults + index;
            node = node->Previous;
        }
        if (node->Key >= static_cast<std::int32_t>(id)) {
            if (!node) node = head;
            if (node != head && node->Records[index].Font != nullptr) return node->Records + index;
        }
    }
    return p->Defaults + index;
}
REIMPL_REPLACE(0x1401c3140, leaf::Find_Override_Record_KW);
}
