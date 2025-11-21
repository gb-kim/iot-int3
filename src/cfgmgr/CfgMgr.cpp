#include <stdio.h>
#include <cstdio>
#include <iostream>
#include "CfgMgr.h"
#include "stringbuffer.h"
#include "writer.h"
#include "prettywriter.h"
#include "dw_features.h"
#include "FileUtil.h"
#include "LogUtil.h"
#include "aes.h"


#if (0)
static bool  g_EncFlag = true;
#else
static bool  g_EncFlag = false;
#endif


#define MEM_FREE(p)          { if (p) free(p) ; p = nullptr; }
#define SAFE_FREE(p)         { if (p) delete p; p = nullptr; }


#define  AES_ENC_KEY    { 0x4B, 0x4A, 0x2E, 0x4C, 0x45, 0x45, 0x5E, 0x5E,  \
                          0x01, 0x02, 0x03, 0x04, 0x03, 0x02, 0x01, 0x00 }
#define  AES_ENC_IV     { 0x01, 0x02, 0x03, 0x04, 0xAA, 0xBB, 0xCC, 0xDD,  \
                          0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }


CfgMgr* CfgMgr::m_pInstance = nullptr;

CfgMgr::CfgMgr()
{
    // elements should be initialized as nullptr
//    m_chartConfigElement              = nullptr;
}

CfgMgr::~CfgMgr()
{
}

CfgMgr* CfgMgr::GetInstance()
{
    if (m_pInstance == nullptr)
	{
		m_pInstance = new CfgMgr();
	}
	return m_pInstance;
}

int32_t CfgMgr::read_config(std::string path, char** ppData, int32_t *nSize, bool bDec)
{
	if (dutil::IsFileExist(path) == false) return -1;
	
	// allocate zero-terminated string buffer
    uint8_t*  pBuf = nullptr;
	int32_t   nBuf = dutil::GetFileSize(path);
	
	if (nBuf <= 0) return -2;
	
    pBuf = static_cast<uint8_t*>(calloc(static_cast<size_t>(nBuf + 1), sizeof(char)));
    if (pBuf == nullptr) return -3;
	
    if (dutil::ReadFile(path, reinterpret_cast<char*>(pBuf), nBuf) != 0)
	{
        MEM_FREE(pBuf)
		return -4;
	}
	
	*nSize = nBuf;
	
	if (bDec)
	{
		if ((nBuf % AES_BLOCKLEN) != 0 ) return -5;
		
		struct AES_ctx  ctx;
        uint8_t         aeskey[] = AES_ENC_KEY;
        uint8_t         aesiv[]  = AES_ENC_IV;
		AES_init_ctx_iv(&ctx, aeskey, aesiv);
        AES_CBC_decrypt_buffer(&ctx, pBuf, static_cast<uint32_t>(nBuf));
        *nSize = static_cast<int>(strlen(reinterpret_cast<char*>(pBuf)));
	}
	
    *ppData = reinterpret_cast<char*>(pBuf);
	
	return 0;
}

int32_t CfgMgr::write_config(std::string path, bool bEnc)
{
    //m_chartConfigElement->ToJSON();

	StringBuffer  sb;
	PrettyWriter<StringBuffer> writer(sb); 
	m_doc.Accept(writer);
	
	const char* pData = sb.GetString();
    int32_t     nData = static_cast<int32_t>(strlen(pData));
	
	if (bEnc)
	{
        uint8_t*  pBuf = nullptr;
        int32_t   nBuf = static_cast<int32_t>(strlen(pData));
		
		nBuf = (nData / AES_BLOCKLEN) * AES_BLOCKLEN;
		if ( (nData % AES_BLOCKLEN) != 0 ) nBuf += AES_BLOCKLEN;
		
        pBuf = static_cast<uint8_t*>(calloc(static_cast<size_t>(nBuf), sizeof(uint8_t)));
        if (pBuf == nullptr) return -1;
		
        memcpy(pBuf, pData, static_cast<size_t>(nData));
	
		struct AES_ctx  ctx;
        uint8_t         aeskey[] = AES_ENC_KEY;
        uint8_t         aesiv[]  = AES_ENC_IV;
		AES_init_ctx_iv(&ctx, aeskey, aesiv);
        AES_CBC_encrypt_buffer(&ctx, pBuf, static_cast<uint32_t>(nBuf));
		
        if (dutil::WriteFile(path, reinterpret_cast<char*>(pBuf), nBuf) != 0)
		{
			free(pBuf);
			return -2;
		}
		free(pBuf);
	}
	else
	{
        if (dutil::WriteFile(path, const_cast<char*>(pData), nData) != 0)
			return -3;
    }
	return 0;
}

bool CfgMgr::init_element(Document& doc)
{
    //SAFE_FREE(m_chartConfigElement)


    //m_chartConfigElement             = new ChartConfigElement(doc);

	return true;
}

int32_t CfgMgr::LoadCfg(std::string path)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
	
    char*    pData = nullptr;
	int32_t  nSize = 0;

	if (read_config(path, &pData, &nSize, g_EncFlag) == 0)
	{
		// decode strings to new buffers
		ParseResult result = m_doc.Parse(pData);
		if (result.IsError())
		{
            DPRINTF("warning: fail to parse config file (code: %d, offset: %d)\r\n",
                    result.Code(), static_cast<int>(result.Offset()));
            MEM_FREE(pData)
		}
		else
		{
			// success to parse json string
            MEM_FREE(pData)
			init_element(m_doc);
			return 0;
		}
	}

	// if no config file or error, create default config element and save it
	DPRINTF("init json config as default \r\n");
	m_doc.SetObject(); // make an empty document object
	init_element(m_doc);
	write_config(path, g_EncFlag);
	return 0;
}

int32_t CfgMgr::SaveCfg(std::string path)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
	int32_t nRet = write_config(path, g_EncFlag);
	return nRet;
}

int32_t CfgMgr::ExportConfig(std::string path)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    char*    pData = nullptr;
	int32_t  nSize = 0;
	
	Document  doc;
	
	if (read_config(JSON_CFG_FILE_PATH, &pData, &nSize, g_EncFlag) == 0)
	{
		// decode strings to new buffers
		ParseResult result = doc.Parse(pData);
		if (result.IsError())
		{
            DPRINTF("warning: fail to parse config file (code: %d, offset: %d)\r\n",
                    result.Code(), static_cast<int>(result.Offset()));
            MEM_FREE(pData)
			return -1;
		}
		else
		{
			// success to parse json string
            MEM_FREE(pData)
		}
	}
	else
	{
		return -2; // file not found
	}
	
	StringBuffer  sb;
	PrettyWriter<StringBuffer> writer(sb);
	doc.Accept(writer);
	
	const char* pszData = sb.GetString();
    if (dutil::WriteFile(path, const_cast<char*>(pszData), static_cast<int>(strlen(pszData))) != 0)
	{
		return -3; // file writing error
	}
	
	return 0;
}

int32_t CfgMgr::ImportConfig(std::string path)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
	
	char     pPincode[16];
	int32_t  nPincode;
	
    char*    pData = nullptr;
	int32_t  nSize = 0;
	
	if (read_config(path, &pData, &nSize, false) == 0) // read config from plain text file
	{
		// check if json format is correct or not
		Document  tmp_doc;
		ParseResult result = tmp_doc.Parse(pData);
		if (result.IsError())
		{
            DPRINTF("error 1: fail to parse config file (code: %d, offset: %d)\r\n", result.Code(),
                    static_cast<int>(result.Offset()));
            MEM_FREE(pData)
			return -1;
		}
		
		// decode strings to new buffers
		result = m_doc.Parse(pData);
		if (result.IsError())
		{
            DPRINTF("error 2: fail to parse config file (code: %d, offset: %d)\r\n",
                    result.Code(), static_cast<int>(result.Offset()));
            MEM_FREE(pData)
			return -2;
		}
		else
		{
			// success to parse json string
            MEM_FREE(pData)
			init_element(m_doc);
			
			write_config(JSON_CFG_FILE_PATH, g_EncFlag);
		}
	}
	return 0;
}
