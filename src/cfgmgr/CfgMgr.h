#ifndef CFG_MGR_H
#define CFG_MGR_H

#include <stdint.h>
#include <pthread.h>
#include <map>
#include <mutex>

#include "dw_features.h"
#include "dw_types.h"
#include "document.h"

#define JSON_CFG_FILE_NAME         DW_MODEL_PREFIX "cfg.dat"


#if (F_RUN_ON_WINDOWS)
    #define JSON_CFG_FILE_PATH     "./" JSON_CFG_FILE_NAME
#else
    #define JSON_CFG_FILE_PATH     "/app/" JSON_CFG_FILE_NAME
#endif


#define CFG_LOAD()           CfgMgr::GetInstance()->LoadCfg(JSON_CFG_FILE_PATH)
#define CFG_SAVE()           CfgMgr::GetInstance()->SaveCfg(JSON_CFG_FILE_PATH)

//#define CFG_CHART            CfgMgr::GetInstance()->GetChartConfigElement()


using namespace rapidjson;

class CfgMgr
{
private:
    CfgMgr();
    ~CfgMgr();

    int32_t read_config(std::string path, char** ppData, int32_t *nSize, bool bDec);
    int32_t write_config(std::string path, bool bEnc);
    bool    init_element(Document& doc);

public:
    static CfgMgr* GetInstance();

    int32_t LoadCfg(std::string path);
    int32_t SaveCfg(std::string path);

    int32_t ExportConfig(std::string path);
    int32_t ImportConfig(std::string path);

private:
    static CfgMgr*                   m_pInstance;
    std::mutex                       m_mLock;

    Document                         m_doc;
};

#endif //CFG_MGR_H
