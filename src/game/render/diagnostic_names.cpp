#include "diagnostic_names.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
namespace {
constexpr std::uint8_t video_switch[]={
    0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,
    24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,
    48,49,50,51,52,53,54,55,56,124,57,58,59,60,124,124,124,124,61,62,124,63,64,124,
    124,65,66,67,124,124,124,124,124,124,124,68,69,70,124,71,72,124,124,73,124,74,75,76,
    77,78,124,79,80,124,81,82,83,124,124,84,124,124,124,124,124,124,124,85,86,87,88,89,
    90,91,92,93,94,95,96,97,124,98,124,99,100,101,102,103,104,105,106,107,108,109,124,124,
    110,111,112,113,114,115,116,117,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,
    124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,
    124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,
    124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,
    124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,124,118,119,120,121,122,123,
};
constexpr std::uint8_t rpc_switch[]={
    0,1,2,151,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,
    23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,151,40,41,42,43,44,45,
    46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,
    70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,
    94,95,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,
    151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,
    151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,96,97,98,99,100,
    101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,
    125,126,127,128,129,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,
    151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,
    151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,
    151,130,131,132,133,134,135,151,151,151,151,136,137,138,139,140,141,142,143,144,145,146,147,148,
    151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,
    151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,
    151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,151,
    151,151,151,151,151,151,151,151,151,151,151,151,151,149,150,
};
}
const char* Diagnostic_Name(std::int32_t error_code) noexcept

{
  if (error_code < -0x7ff6bffa) {
    if (error_code == -0x7ff6bffb) {
      return "CERTSRV_E_INVALID_CA_CERTIFICATE";  // CERTSRV_E_INVALID_CA_CERTIFICATE
    }
    if (error_code < -0x7ff8f939) {
      if (error_code == -0x7ff8f93a) {
switchD_1400097e9_caseD_6c6:
        return "RPC_S_INVALID_BOUND";  // RPC_S_INVALID_BOUND
      }
      if (error_code < -0x7ffb2fef) {
        if (error_code == -0x7ffb2ff0) {
          return "XACT_E_UNKNOWNRMGRID";  // XACT_E_UNKNOWNRMGRID
        }
        if (error_code < -0x7ffbfe02) {
          if (error_code == -0x7ffbfe03) {
            return "CO_E_OBJNOTCONNECTED";  // CO_E_OBJNOTCONNECTED
          }
          if (error_code < -0x7ffd735c) {
            if (error_code == -0x7ffd735d) {
              return "TYPE_E_CANTCREATETMPFILE";  // TYPE_E_CANTCREATETMPFILE
            }
            if (error_code < -0x7ffefeec) {
              if (error_code == -0x7ffefeed) {
                return "RPC_E_INVALID_IPID";  // RPC_E_INVALID_IPID
              }
              if (error_code < -0x7fffbfd4) {
                if (error_code == -0x7fffbfd5) {
                  return "CO_E_NO_SECCTX_IN_ACTIVATE";  // CO_E_NO_SECCTX_IN_ACTIVATE
                }
                if (error_code < -0x7fffbfea) {
                  if (error_code == -0x7fffbfeb) {
                    return "CO_E_WRONG_SERVER_IDENTITY";  // CO_E_WRONG_SERVER_IDENTITY
                  }
                  if (error_code < -0x7fffbff5) {
                    if (error_code == -0x7fffbff6) {
                      return "CO_E_INIT_RPC_CHANNEL";  // CO_E_INIT_RPC_CHANNEL
                    }
                    if (error_code < -0x7fffbffa) {
                      if (error_code == -0x7fffbffb) {
                        return "E_FAIL";  // E_FAIL
                      }
                      if (error_code == -0x7ffffff6) {
                        return "E_PENDING";  // E_PENDING
                      }
                      if (error_code == -0x7fffbfff) {
                        return "E_NOTIMPL";  // E_NOTIMPL
                      }
                      if (error_code == -0x7fffbffe) {
                        return "E_NOINTERFACE";  // E_NOINTERFACE
                      }
                      if (error_code == -0x7fffbffd) {
                        return "E_POINTER";  // E_POINTER
                      }
                      if (error_code == -0x7fffbffc) {
                        return "E_ABORT";  // E_ABORT
                      }
                    }
                    else {
                      if (error_code == -0x7fffbffa) {
                        return "CO_E_INIT_TLS";  // CO_E_INIT_TLS
                      }
                      if (error_code == -0x7fffbff9) {
                        return "CO_E_INIT_SHARED_ALLOCATOR";  // CO_E_INIT_SHARED_ALLOCATOR
                      }
                      if (error_code == -0x7fffbff8) {
                        return "CO_E_INIT_MEMORY_ALLOCATOR";  // CO_E_INIT_MEMORY_ALLOCATOR
                      }
                      if (error_code == -0x7fffbff7) {
                        return "CO_E_INIT_CLASS_CACHE";  // CO_E_INIT_CLASS_CACHE
                      }
                    }
                  }
                  else {
                    switch(error_code) {
                    case -0x7fffbff5:
                      return "CO_E_INIT_TLS_SET_CHANNEL_CONTROL";  // CO_E_INIT_TLS_SET_CHANNEL_CONTROL
                    case -0x7fffbff4:
                      return "CO_E_INIT_TLS_CHANNEL_CONTROL";  // CO_E_INIT_TLS_CHANNEL_CONTROL
                    case -0x7fffbff3:
                      return "CO_E_INIT_UNACCEPTED_USER_ALLOCATOR";  // CO_E_INIT_UNACCEPTED_USER_ALLOCATOR
                    case -0x7fffbff2:
                      return "CO_E_INIT_SCM_MUTEX_EXISTS";  // CO_E_INIT_SCM_MUTEX_EXISTS
                    case -0x7fffbff1:
                      return "CO_E_INIT_SCM_FILE_MAPPING_EXISTS";  // CO_E_INIT_SCM_FILE_MAPPING_EXISTS
                    case -0x7fffbff0:
                      return "CO_E_INIT_SCM_MAP_VIEW_OF_FILE";  // CO_E_INIT_SCM_MAP_VIEW_OF_FILE
                    case -0x7fffbfef:
                      return "CO_E_INIT_SCM_EXEC_FAILURE";  // CO_E_INIT_SCM_EXEC_FAILURE
                    case -0x7fffbfee:
                      return "CO_E_INIT_ONLY_SINGLE_THREADED";  // CO_E_INIT_ONLY_SINGLE_THREADED
                    case -0x7fffbfed:
                      return "CO_E_CANT_REMOTE";  // CO_E_CANT_REMOTE
                    case -0x7fffbfec:
                      return "CO_E_BAD_SERVER_NAME";  // CO_E_BAD_SERVER_NAME
                    }
                  }
                }
                else {
                  switch(error_code) {
                  case -0x7fffbfea:
                    return "CO_E_OLE1DDE_DISABLED";  // CO_E_OLE1DDE_DISABLED
                  case -0x7fffbfe9:
                    return "CO_E_RUNAS_SYNTAX";  // CO_E_RUNAS_SYNTAX
                  case -0x7fffbfe8:
                    return "CO_E_CREATEPROCESS_FAILURE";  // CO_E_CREATEPROCESS_FAILURE
                  case -0x7fffbfe7:
                    return "CO_E_RUNAS_CREATEPROCESS_FAILURE";  // CO_E_RUNAS_CREATEPROCESS_FAILURE
                  case -0x7fffbfe6:
                    return "CO_E_RUNAS_LOGON_FAILURE";  // CO_E_RUNAS_LOGON_FAILURE
                  case -0x7fffbfe5:
                    return "CO_E_LAUNCH_PERMSSION_DENIED";  // CO_E_LAUNCH_PERMSSION_DENIED
                  case -0x7fffbfe4:
                    return "CO_E_START_SERVICE_FAILURE";  // CO_E_START_SERVICE_FAILURE
                  case -0x7fffbfe3:
                    return "CO_E_REMOTE_COMMUNICATION_FAILURE";  // CO_E_REMOTE_COMMUNICATION_FAILURE
                  case -0x7fffbfe2:
                    return "CO_E_SERVER_START_TIMEOUT";  // CO_E_SERVER_START_TIMEOUT
                  case -0x7fffbfe1:
                    return "CO_E_CLSREG_INCONSISTENT";  // CO_E_CLSREG_INCONSISTENT
                  case -0x7fffbfe0:
                    return "CO_E_IIDREG_INCONSISTENT";  // CO_E_IIDREG_INCONSISTENT
                  case -0x7fffbfdf:
                    return "CO_E_NOT_SUPPORTED";  // CO_E_NOT_SUPPORTED
                  case -0x7fffbfde:
                    return "CO_E_RELOAD_DLL";  // CO_E_RELOAD_DLL
                  case -0x7fffbfdd:
                    return "CO_E_MSI_ERROR";  // CO_E_MSI_ERROR
                  case -0x7fffbfdc:
                    return "CO_E_ATTEMPT_TO_CREATE_OUTSIDE_CLIENT_CONTEXT";  // CO_E_ATTEMPT_TO_CREATE_OUTSIDE_CLIENT_CONTEXT
                  case -0x7fffbfdb:
                    return "CO_E_SERVER_PAUSED";  // CO_E_SERVER_PAUSED
                  case -0x7fffbfda:
                    return "CO_E_SERVER_NOT_PAUSED";  // CO_E_SERVER_NOT_PAUSED
                  case -0x7fffbfd9:
                    return "CO_E_CLASS_DISABLED";  // CO_E_CLASS_DISABLED
                  case -0x7fffbfd8:
                    return "CO_E_CLRNOTAVAILABLE";  // CO_E_CLRNOTAVAILABLE
                  case -0x7fffbfd7:
                    return "CO_E_ASYNC_WORK_REJECTED";  // CO_E_ASYNC_WORK_REJECTED
                  case -0x7fffbfd6:
                    return "CO_E_SERVER_INIT_TIMEOUT";  // CO_E_SERVER_INIT_TIMEOUT
                  }
                }
              }
              else if (error_code < -0x7ffeffee) {
                if (error_code == -0x7ffeffef) {
                  return "RPC_E_CANTCALLOUT_AGAIN";  // RPC_E_CANTCALLOUT_AGAIN
                }
                if (error_code < -0x7ffefff9) {
                  if (error_code == -0x7ffefffa) {
                    return "RPC_E_CONNECTION_TERMINATED";  // RPC_E_CONNECTION_TERMINATED
                  }
                  if (error_code < -0x7ffefffe) {
                    if (error_code == -0x7ffeffff) {
                      return "RPC_E_CALL_REJECTED";  // RPC_E_CALL_REJECTED
                    }
                    if (error_code == -0x7fffbfd0) {
                      return "CO_E_TRACKER_CONFIG";  // CO_E_TRACKER_CONFIG
                    }
                    if (error_code == -0x7fffbfcf) {
                      return "CO_E_THREADPOOL_CONFIG";  // CO_E_THREADPOOL_CONFIG
                    }
                    if (error_code == -0x7fffbfce) {
                      return "CO_E_SXS_CONFIG";  // CO_E_SXS_CONFIG
                    }
                    if (error_code == -0x7fffbfcd) {
                      return "CO_E_MALFORMED_SPN";  // CO_E_MALFORMED_SPN
                    }
                    if (error_code == -0x7fff0001) {
                      return "E_UNEXPECTED";  // E_UNEXPECTED
                    }
                  }
                  else {
                    if (error_code == -0x7ffefffe) {
                      return "RPC_E_CALL_CANCELED";  // RPC_E_CALL_CANCELED
                    }
                    if (error_code == -0x7ffefffd) {
                      return "RPC_E_CANTPOST_INSENDCALL";  // RPC_E_CANTPOST_INSENDCALL
                    }
                    if (error_code == -0x7ffefffc) {
                      return "RPC_E_CANTCALLOUT_INASYNCCALL";  // RPC_E_CANTCALLOUT_INASYNCCALL
                    }
                    if (error_code == -0x7ffefffb) {
                      return "RPC_E_CANTCALLOUT_INEXTERNALCALL";  // RPC_E_CANTCALLOUT_INEXTERNALCALL
                    }
                  }
                }
                else {
                  switch(error_code) {
                  case -0x7ffefff9:
                    return "RPC_E_SERVER_DIED";  // RPC_E_SERVER_DIED
                  case -0x7ffefff8:
                    return "RPC_E_CLIENT_DIED";  // RPC_E_CLIENT_DIED
                  case -0x7ffefff7:
                    return "RPC_E_INVALID_DATAPACKET";  // RPC_E_INVALID_DATAPACKET
                  case -0x7ffefff6:
                    return "RPC_E_CANTTRANSMIT_CALL";  // RPC_E_CANTTRANSMIT_CALL
                  case -0x7ffefff5:
                    return "RPC_E_CLIENT_CANTMARSHAL_DATA";  // RPC_E_CLIENT_CANTMARSHAL_DATA
                  case -0x7ffefff4:
                    return "RPC_E_CLIENT_CANTUNMARSHAL_DATA";  // RPC_E_CLIENT_CANTUNMARSHAL_DATA
                  case -0x7ffefff3:
                    return "RPC_E_SERVER_CANTMARSHAL_DATA";  // RPC_E_SERVER_CANTMARSHAL_DATA
                  case -0x7ffefff2:
                    return "RPC_E_SERVER_CANTUNMARSHAL_DATA";  // RPC_E_SERVER_CANTUNMARSHAL_DATA
                  case -0x7ffefff1:
                    return "RPC_E_INVALID_DATA";  // RPC_E_INVALID_DATA
                  case -0x7ffefff0:
                    return "RPC_E_INVALID_PARAMETER";  // RPC_E_INVALID_PARAMETER
                  }
                }
              }
              else if (error_code < -0x7ffefef6) {
                if (error_code == -0x7ffefef7) {
                  return "RPC_E_RETRY";  // RPC_E_RETRY
                }
                if (error_code < -0x7ffefefb) {
                  if (error_code == -0x7ffefefc) {
                    return "RPC_E_FAULT";  // RPC_E_FAULT
                  }
                  if (error_code == -0x7ffeffee) {
                    return "RPC_E_SERVER_DIED_DNE";  // RPC_E_SERVER_DIED_DNE
                  }
                  if (error_code == -0x7ffeff00) {
                    return "RPC_E_SYS_CALL_FAILED";  // RPC_E_SYS_CALL_FAILED
                  }
                  if (error_code == -0x7ffefeff) {
                    return "RPC_E_OUT_OF_RESOURCES";  // RPC_E_OUT_OF_RESOURCES
                  }
                  if (error_code == -0x7ffefefe) {
                    return "RPC_E_ATTEMPTED_MULTITHREAD";  // RPC_E_ATTEMPTED_MULTITHREAD
                  }
                  if (error_code == -0x7ffefefd) {
                    return "RPC_E_NOT_REGISTERED";  // RPC_E_NOT_REGISTERED
                  }
                }
                else {
                  if (error_code == -0x7ffefefb) {
                    return "RPC_E_SERVERFAULT";  // RPC_E_SERVERFAULT
                  }
                  if (error_code == -0x7ffefefa) {
                    return "RPC_E_CHANGED_MODE";  // RPC_E_CHANGED_MODE
                  }
                  if (error_code == -0x7ffefef9) {
                    return "RPC_E_INVALIDMETHOD";  // RPC_E_INVALIDMETHOD
                  }
                  if (error_code == -0x7ffefef8) {
                    return "RPC_E_DISCONNECTED";  // RPC_E_DISCONNECTED
                  }
                }
              }
              else {
                if (error_code == -0x7ffefef6) {
                  return "RPC_E_SERVERCALL_RETRYLATER";  // RPC_E_SERVERCALL_RETRYLATER
                }
                if (error_code == -0x7ffefef5) {
                  return "RPC_E_SERVERCALL_REJECTED";  // RPC_E_SERVERCALL_REJECTED
                }
                if (error_code == -0x7ffefef4) {
                  return "RPC_E_INVALID_CALLDATA";  // RPC_E_INVALID_CALLDATA
                }
                if (error_code == -0x7ffefef3) {
                  return "RPC_E_CANTCALLOUT_ININPUTSYNCCALL";  // RPC_E_CANTCALLOUT_ININPUTSYNCCALL
                }
                if (error_code == -0x7ffefef2) {
                  return "RPC_E_WRONG_THREAD";  // RPC_E_WRONG_THREAD
                }
                if (error_code == -0x7ffefef1) {
                  return "RPC_E_THREAD_NOT_INIT";  // RPC_E_THREAD_NOT_INIT
                }
                if (error_code == -0x7ffefef0) {
                  return "RPC_E_VERSION_MISMATCH";  // RPC_E_VERSION_MISMATCH
                }
                if (error_code == -0x7ffefeef) {
                  return "RPC_E_INVALID_HEADER";  // RPC_E_INVALID_HEADER
                }
                if (error_code == -0x7ffefeee) {
                  return "RPC_E_INVALID_EXTENSION";  // RPC_E_INVALID_EXTENSION
                }
              }
            }
            else if (error_code < -0x7ffe0000) {
              if (error_code == -0x7ffe0001) {
                return "RPC_E_UNEXPECTED";  // RPC_E_UNEXPECTED
              }
              switch(error_code) {
              case -0x7ffefeec:
                return "RPC_E_INVALID_OBJECT";  // RPC_E_INVALID_OBJECT
              case -0x7ffefeeb:
                return "RPC_S_CALLPENDING";  // RPC_S_CALLPENDING
              case -0x7ffefeea:
                return "RPC_S_WAITONTIMER";  // RPC_S_WAITONTIMER
              case -0x7ffefee9:
                return "RPC_E_CALL_COMPLETE";  // RPC_E_CALL_COMPLETE
              case -0x7ffefee8:
                return "RPC_E_UNSECURE_CALL";  // RPC_E_UNSECURE_CALL
              case -0x7ffefee7:
                return "RPC_E_TOO_LATE";  // RPC_E_TOO_LATE
              case -0x7ffefee6:
                return "RPC_E_NO_GOOD_SECURITY_PACKAGES";  // RPC_E_NO_GOOD_SECURITY_PACKAGES
              case -0x7ffefee5:
                return "RPC_E_ACCESS_DENIED";  // RPC_E_ACCESS_DENIED
              case -0x7ffefee4:
                return "RPC_E_REMOTE_DISABLED";  // RPC_E_REMOTE_DISABLED
              case -0x7ffefee3:
                return "RPC_E_INVALID_OBJREF";  // RPC_E_INVALID_OBJREF
              case -0x7ffefee2:
                return "RPC_E_NO_CONTEXT";  // RPC_E_NO_CONTEXT
              case -0x7ffefee1:
                return "RPC_E_TIMEOUT";  // RPC_E_TIMEOUT
              case -0x7ffefee0:
                return "RPC_E_NO_SYNC";  // RPC_E_NO_SYNC
              case -0x7ffefedf:
                return "RPC_E_FULLSIC_REQUIRED";  // RPC_E_FULLSIC_REQUIRED
              case -0x7ffefede:
                return "RPC_E_INVALID_STD_NAME";  // RPC_E_INVALID_STD_NAME
              case -0x7ffefedd:
                return "CO_E_FAILEDTOIMPERSONATE";  // CO_E_FAILEDTOIMPERSONATE
              case -0x7ffefedc:
                return "CO_E_FAILEDTOGETSECCTX";  // CO_E_FAILEDTOGETSECCTX
              case -0x7ffefedb:
                return "CO_E_FAILEDTOOPENTHREADTOKEN";  // CO_E_FAILEDTOOPENTHREADTOKEN
              case -0x7ffefeda:
                return "CO_E_FAILEDTOGETTOKENINFO";  // CO_E_FAILEDTOGETTOKENINFO
              case -0x7ffefed9:
                return "CO_E_TRUSTEEDOESNTMATCHCLIENT";  // CO_E_TRUSTEEDOESNTMATCHCLIENT
              case -0x7ffefed8:
                return "CO_E_FAILEDTOQUERYCLIENTBLANKET";  // CO_E_FAILEDTOQUERYCLIENTBLANKET
              case -0x7ffefed7:
                return "CO_E_FAILEDTOSETDACL";  // CO_E_FAILEDTOSETDACL
              case -0x7ffefed6:
                return "CO_E_ACCESSCHECKFAILED";  // CO_E_ACCESSCHECKFAILED
              case -0x7ffefed5:
                return "CO_E_NETACCESSAPIFAILED";  // CO_E_NETACCESSAPIFAILED
              case -0x7ffefed4:
                return "CO_E_WRONGTRUSTEENAMESYNTAX";  // CO_E_WRONGTRUSTEENAMESYNTAX
              case -0x7ffefed3:
                return "CO_E_INVALIDSID";  // CO_E_INVALIDSID
              case -0x7ffefed2:
                return "CO_E_CONVERSIONFAILED";  // CO_E_CONVERSIONFAILED
              case -0x7ffefed1:
                return "CO_E_NOMATCHINGSIDFOUND";  // CO_E_NOMATCHINGSIDFOUND
              case -0x7ffefed0:
                return "CO_E_LOOKUPACCSIDFAILED";  // CO_E_LOOKUPACCSIDFAILED
              case -0x7ffefecf:
                return "CO_E_NOMATCHINGNAMEFOUND";  // CO_E_NOMATCHINGNAMEFOUND
              case -0x7ffefece:
                return "CO_E_LOOKUPACCNAMEFAILED";  // CO_E_LOOKUPACCNAMEFAILED
              case -0x7ffefecd:
                return "CO_E_SETSERLHNDLFAILED";  // CO_E_SETSERLHNDLFAILED
              case -0x7ffefecc:
                return "CO_E_FAILEDTOGETWINDIR";  // CO_E_FAILEDTOGETWINDIR
              case -0x7ffefecb:
                return "CO_E_PATHTOOLONG";  // CO_E_PATHTOOLONG
              case -0x7ffefeca:
                return "CO_E_FAILEDTOGENUUID";  // CO_E_FAILEDTOGENUUID
              case -0x7ffefec9:
                return "CO_E_FAILEDTOCREATEFILE";  // CO_E_FAILEDTOCREATEFILE
              case -0x7ffefec8:
                return "CO_E_FAILEDTOCLOSEHANDLE";  // CO_E_FAILEDTOCLOSEHANDLE
              case -0x7ffefec7:
                return "CO_E_EXCEEDSYSACLLIMIT";  // CO_E_EXCEEDSYSACLLIMIT
              case -0x7ffefec6:
                return "CO_E_ACESINWRONGORDER";  // CO_E_ACESINWRONGORDER
              case -0x7ffefec5:
                return "CO_E_INCOMPATIBLESTREAMVERSION";  // CO_E_INCOMPATIBLESTREAMVERSION
              case -0x7ffefec4:
                return "CO_E_FAILEDTOOPENPROCESSTOKEN";  // CO_E_FAILEDTOOPENPROCESSTOKEN
              case -0x7ffefec3:
                return "CO_E_DECODEFAILED";  // CO_E_DECODEFAILED
              case -0x7ffefec1:
                return "CO_E_ACNOTINITIALIZED";  // CO_E_ACNOTINITIALIZED
              case -0x7ffefec0:
                return "CO_E_CANCEL_DISABLED";  // CO_E_CANCEL_DISABLED
              }
            }
            else if (error_code < -0x7ffd7fe9) {
              if (error_code == -0x7ffd7fea) {
                return "TYPE_E_BUFFERTOOSMALL";  // TYPE_E_BUFFERTOOSMALL
              }
              switch(error_code) {
              case -0x7ffdffff:
                return "DISP_E_UNKNOWNINTERFACE";  // DISP_E_UNKNOWNINTERFACE
              case -0x7ffdfffd:
                return "DISP_E_MEMBERNOTFOUND";  // DISP_E_MEMBERNOTFOUND
              case -0x7ffdfffc:
                return "DISP_E_PARAMNOTFOUND";  // DISP_E_PARAMNOTFOUND
              case -0x7ffdfffb:
                return "DISP_E_TYPEMISMATCH";  // DISP_E_TYPEMISMATCH
              case -0x7ffdfffa:
                return "DISP_E_UNKNOWNNAME";  // DISP_E_UNKNOWNNAME
              case -0x7ffdfff9:
                return "DISP_E_NONAMEDARGS";  // DISP_E_NONAMEDARGS
              case -0x7ffdfff8:
                return "DISP_E_BADVARTYPE";  // DISP_E_BADVARTYPE
              case -0x7ffdfff7:
                return "DISP_E_EXCEPTION";  // DISP_E_EXCEPTION
              case -0x7ffdfff6:
                return "DISP_E_OVERFLOW";  // DISP_E_OVERFLOW
              case -0x7ffdfff5:
                return "DISP_E_BADINDEX";  // DISP_E_BADINDEX
              case -0x7ffdfff4:
                return "DISP_E_UNKNOWNLCID";  // DISP_E_UNKNOWNLCID
              case -0x7ffdfff3:
                return "DISP_E_ARRAYISLOCKED";  // DISP_E_ARRAYISLOCKED
              case -0x7ffdfff2:
                return "DISP_E_BADPARAMCOUNT";  // DISP_E_BADPARAMCOUNT
              case -0x7ffdfff1:
                return "DISP_E_PARAMNOTOPTIONAL";  // DISP_E_PARAMNOTOPTIONAL
              case -0x7ffdfff0:
                return "DISP_E_BADCALLEE";  // DISP_E_BADCALLEE
              case -0x7ffdffef:
                return "DISP_E_NOTACOLLECTION";  // DISP_E_NOTACOLLECTION
              case -0x7ffdffee:
                return "DISP_E_DIVBYZERO";  // DISP_E_DIVBYZERO
              case -0x7ffdffed:
                return "DISP_E_BUFFERTOOSMALL";  // DISP_E_BUFFERTOOSMALL
              }
            }
            else if (error_code < -0x7ffd7fd3) {
              if (error_code == -0x7ffd7fd4) {
                return "TYPE_E_AMBIGUOUSNAME";  // TYPE_E_AMBIGUOUSNAME
              }
              if (error_code < -0x7ffd7fd8) {
                if (error_code == -0x7ffd7fd9) {
                  return "TYPE_E_UNDEFINEDTYPE";  // TYPE_E_UNDEFINEDTYPE
                }
                if (error_code == -0x7ffd7fe9) {
                  return "TYPE_E_FIELDNOTFOUND";  // TYPE_E_FIELDNOTFOUND
                }
                if (error_code == -0x7ffd7fe8) {
                  return "TYPE_E_INVDATAREAD";  // TYPE_E_INVDATAREAD
                }
                if (error_code == -0x7ffd7fe7) {
                  return "TYPE_E_UNSUPFORMAT";  // TYPE_E_UNSUPFORMAT
                }
                if (error_code == -0x7ffd7fe4) {
                  return "TYPE_E_REGISTRYACCESS";  // TYPE_E_REGISTRYACCESS
                }
                if (error_code == -0x7ffd7fe3) {
                  return "TYPE_E_LIBNOTREGISTERED";  // TYPE_E_LIBNOTREGISTERED
                }
              }
              else {
                if (error_code == -0x7ffd7fd8) {
                  return "TYPE_E_QUALIFIEDNAMEDISALLOWED";  // TYPE_E_QUALIFIEDNAMEDISALLOWED
                }
                if (error_code == -0x7ffd7fd7) {
                  return "TYPE_E_INVALIDSTATE";  // TYPE_E_INVALIDSTATE
                }
                if (error_code == -0x7ffd7fd6) {
                  return "TYPE_E_WRONGTYPEKIND";  // TYPE_E_WRONGTYPEKIND
                }
                if (error_code == -0x7ffd7fd5) {
                  return "TYPE_E_ELEMENTNOTFOUND";  // TYPE_E_ELEMENTNOTFOUND
                }
              }
            }
            else if (error_code < -0x7ffd7739) {
              if (error_code == -0x7ffd773a) {
                return "TYPE_E_DUPLICATEID";  // TYPE_E_DUPLICATEID
              }
              if (error_code == -0x7ffd7fd3) {
                return "TYPE_E_NAMECONFLICT";  // TYPE_E_NAMECONFLICT
              }
              if (error_code == -0x7ffd7fd2) {
                return "TYPE_E_UNKNOWNLCID";  // TYPE_E_UNKNOWNLCID
              }
              if (error_code == -0x7ffd7fd1) {
                return "TYPE_E_DLLFUNCTIONNOTFOUND";  // TYPE_E_DLLFUNCTIONNOTFOUND
              }
              if (error_code == -0x7ffd7743) {
                return "TYPE_E_BADMODULEKIND";  // TYPE_E_BADMODULEKIND
              }
              if (error_code == -0x7ffd773b) {
                return "TYPE_E_SIZETOOBIG";  // TYPE_E_SIZETOOBIG
              }
            }
            else {
              if (error_code == -0x7ffd7731) {
                return "TYPE_E_INVALIDID";  // TYPE_E_INVALIDID
              }
              if (error_code == -0x7ffd7360) {
                return "TYPE_E_TYPEMISMATCH";  // TYPE_E_TYPEMISMATCH
              }
              if (error_code == -0x7ffd735f) {
                return "TYPE_E_OUTOFBOUNDS";  // TYPE_E_OUTOFBOUNDS
              }
              if (error_code == -0x7ffd735e) {
                return "TYPE_E_IOERROR";  // TYPE_E_IOERROR
              }
            }
          }
          else if (error_code < -0x7ffbfeee) {
            if (error_code == -0x7ffbfeef) {
              return "CLASS_E_CLASSNOTAVAILABLE";  // CLASS_E_CLASSNOTAVAILABLE
            }
            if (error_code < -0x7ffcfdfd) {
              if (error_code == -0x7ffcfdfe) {
                return "STG_E_TERMINATED";  // STG_E_TERMINATED
              }
              if (error_code < -0x7ffcff0f) {
                if (error_code == -0x7ffcff10) {
                  return "STG_E_PROPSETMISMATCHED";  // STG_E_PROPSETMISMATCHED
                }
                if (error_code < -0x7ffcfff6) {
                  if (error_code == -0x7ffcfff7) {
                    return "STG_E_INVALIDPOINTER";  // STG_E_INVALIDPOINTER
                  }
                  if (error_code < -0x7ffcfffc) {
                    if (error_code == -0x7ffcfffd) {
                      return "STG_E_PATHNOTFOUND";  // STG_E_PATHNOTFOUND
                    }
                    if (error_code == -0x7ffd63b6) {
                      return "TYPE_E_CANTLOADLIBRARY";  // TYPE_E_CANTLOADLIBRARY
                    }
                    if (error_code == -0x7ffd637d) {
                      return "TYPE_E_INCONSISTENTPROPFUNCS";  // TYPE_E_INCONSISTENTPROPFUNCS
                    }
                    if (error_code == -0x7ffd637c) {
                      return "TYPE_E_CIRCULARTYPE";  // TYPE_E_CIRCULARTYPE
                    }
                    if (error_code == -0x7ffcffff) {
                      return "STG_E_INVALIDFUNCTION";  // STG_E_INVALIDFUNCTION
                    }
                    if (error_code == -0x7ffcfffe) {
                      return "STG_E_FILENOTFOUND";  // STG_E_FILENOTFOUND
                    }
                  }
                  else {
                    if (error_code == -0x7ffcfffc) {
                      return "STG_E_TOOMANYOPENFILES";  // STG_E_TOOMANYOPENFILES
                    }
                    if (error_code == -0x7ffcfffb) {
                      return "STG_E_ACCESSDENIED";  // STG_E_ACCESSDENIED
                    }
                    if (error_code == -0x7ffcfffa) {
                      return "STG_E_INVALIDHANDLE";  // STG_E_INVALIDHANDLE
                    }
                    if (error_code == -0x7ffcfff8) {
                      return "STG_E_INSUFFICIENTMEMORY";  // STG_E_INSUFFICIENTMEMORY
                    }
                  }
                }
                else if (error_code < -0x7ffcffdf) {
                  if (error_code == -0x7ffcffe0) {
                    return "STG_E_SHAREVIOLATION";  // STG_E_SHAREVIOLATION
                  }
                  if (error_code == -0x7ffcffee) {
                    return "STG_E_NOMOREFILES";  // STG_E_NOMOREFILES
                  }
                  if (error_code == -0x7ffcffed) {
                    return "STG_E_DISKISWRITEPROTECTED";  // STG_E_DISKISWRITEPROTECTED
                  }
                  if (error_code == -0x7ffcffe7) {
                    return "STG_E_SEEKERROR";  // STG_E_SEEKERROR
                  }
                  if (error_code == -0x7ffcffe3) {
                    return "STG_E_WRITEFAULT";  // STG_E_WRITEFAULT
                  }
                  if (error_code == -0x7ffcffe2) {
                    return "STG_E_READFAULT";  // STG_E_READFAULT
                  }
                }
                else {
                  if (error_code == -0x7ffcffdf) {
                    return "STG_E_LOCKVIOLATION";  // STG_E_LOCKVIOLATION
                  }
                  if (error_code == -0x7ffcffb0) {
                    return "STG_E_FILEALREADYEXISTS";  // STG_E_FILEALREADYEXISTS
                  }
                  if (error_code == -0x7ffcffa9) {
                    return "STG_E_INVALIDPARAMETER";  // STG_E_INVALIDPARAMETER
                  }
                  if (error_code == -0x7ffcff90) {
                    return "STG_E_MEDIUMFULL";  // STG_E_MEDIUMFULL
                  }
                }
              }
              else if (error_code < -0x7ffcfdfe) {
                if (error_code == -0x7ffcfdff) {
                  return "STG_E_INCOMPLETE";  // STG_E_INCOMPLETE
                }
                switch(error_code) {
                case -0x7ffcff06:
                  return "STG_E_ABNORMALAPIEXIT";  // STG_E_ABNORMALAPIEXIT
                case -0x7ffcff05:
                  return "STG_E_INVALIDHEADER";  // STG_E_INVALIDHEADER
                case -0x7ffcff04:
                  return "STG_E_INVALIDNAME";  // STG_E_INVALIDNAME
                case -0x7ffcff03:
                  return "STG_E_UNKNOWN";  // STG_E_UNKNOWN
                case -0x7ffcff02:
                  return "STG_E_UNIMPLEMENTEDFUNCTION";  // STG_E_UNIMPLEMENTEDFUNCTION
                case -0x7ffcff01:
                  return "STG_E_INVALIDFLAG";  // STG_E_INVALIDFLAG
                case -0x7ffcff00:
                  return "STG_E_INUSE";  // STG_E_INUSE
                case -0x7ffcfeff:
                  return "STG_E_NOTCURRENT";  // STG_E_NOTCURRENT
                case -0x7ffcfefe:
                  return "STG_E_REVERTED";  // STG_E_REVERTED
                case -0x7ffcfefd:
                  return "STG_E_CANTSAVE";  // STG_E_CANTSAVE
                case -0x7ffcfefc:
                  return "STG_E_OLDFORMAT";  // STG_E_OLDFORMAT
                case -0x7ffcfefb:
                  return "STG_E_OLDDLL";  // STG_E_OLDDLL
                case -0x7ffcfefa:
                  return "STG_E_SHAREREQUIRED";  // STG_E_SHAREREQUIRED
                case -0x7ffcfef9:
                  return "STG_E_NOTFILEBASEDSTORAGE";  // STG_E_NOTFILEBASEDSTORAGE
                case -0x7ffcfef8:
                  return "STG_E_EXTANTMARSHALLINGS";  // STG_E_EXTANTMARSHALLINGS
                case -0x7ffcfef7:
                  return "STG_E_DOCFILECORRUPT";  // STG_E_DOCFILECORRUPT
                case -0x7ffcfef0:
                  return "STG_E_BADBASEADDRESS";  // STG_E_BADBASEADDRESS
                case -0x7ffcfeef:
                  return "STG_E_DOCFILETOOLARGE";  // STG_E_DOCFILETOOLARGE
                case -0x7ffcfeee:
                  return "STG_E_NOTSIMPLEFORMAT";  // STG_E_NOTSIMPLEFORMAT
                }
              }
            }
            else if (error_code < -0x7ffbfff1) {
              if (error_code == -0x7ffbfff2) {
                return "OLE_E_WRONGCOMPOBJ";  // OLE_E_WRONGCOMPOBJ
              }
              if (error_code < -0x7ffbfffc) {
                if (error_code == -0x7ffbfffd) {
                  return "OLE_E_ADVISENOTSUPPORTED";  // OLE_E_ADVISENOTSUPPORTED
                }
                if (error_code < -0x7ffcfcf5) {
                  if (error_code == -0x7ffcfcf6) {
                    return "STG_E_CSS_REGION_MISMATCH";  // STG_E_CSS_REGION_MISMATCH
                  }
                  if (error_code == -0x7ffcfcfb) {
                    return "STG_E_STATUS_COPY_PROTECTION_FAILURE";  // STG_E_STATUS_COPY_PROTECTION_FAILURE
                  }
                  if (error_code == -0x7ffcfcfa) {
                    return "STG_E_CSS_AUTHENTICATION_FAILURE";  // STG_E_CSS_AUTHENTICATION_FAILURE
                  }
                  if (error_code == -0x7ffcfcf9) {
                    return "STG_E_CSS_KEY_NOT_PRESENT";  // STG_E_CSS_KEY_NOT_PRESENT
                  }
                  if (error_code == -0x7ffcfcf8) {
                    return "STG_E_CSS_KEY_NOT_ESTABLISHED";  // STG_E_CSS_KEY_NOT_ESTABLISHED
                  }
                  if (error_code == -0x7ffcfcf7) {
                    return "STG_E_CSS_SCRAMBLED_SECTOR";  // STG_E_CSS_SCRAMBLED_SECTOR
                  }
                }
                else {
                  if (error_code == -0x7ffcfcf5) {
                    return "STG_E_RESETS_EXHAUSTED";  // STG_E_RESETS_EXHAUSTED
                  }
                  if (error_code == -0x7ffc0000) {
                    return "OLE_E_FIRST";  // OLE_E_FIRST
                  }
                  if (error_code == -0x7ffbffff) {
                    return "OLE_E_ADVF";  // OLE_E_ADVF
                  }
                  if (error_code == -0x7ffbfffe) {
                    return "OLE_E_ENUM_NOMORE";  // OLE_E_ENUM_NOMORE
                  }
                }
              }
              else {
                switch(error_code) {
                case -0x7ffbfffc:
                  return "OLE_E_NOCONNECTION";  // OLE_E_NOCONNECTION
                case -0x7ffbfffb:
                  return "OLE_E_NOTRUNNING";  // OLE_E_NOTRUNNING
                case -0x7ffbfffa:
                  return "OLE_E_NOCACHE";  // OLE_E_NOCACHE
                case -0x7ffbfff9:
                  return "OLE_E_BLANK";  // OLE_E_BLANK
                case -0x7ffbfff8:
                  return "OLE_E_CLASSDIFF";  // OLE_E_CLASSDIFF
                case -0x7ffbfff7:
                  return "OLE_E_CANT_GETMONIKER";  // OLE_E_CANT_GETMONIKER
                case -0x7ffbfff6:
                  return "OLE_E_CANT_BINDTOSOURCE";  // OLE_E_CANT_BINDTOSOURCE
                case -0x7ffbfff5:
                  return "OLE_E_STATIC";  // OLE_E_STATIC
                case -0x7ffbfff4:
                  return "OLE_E_PROMPTSAVECANCELLED";  // OLE_E_PROMPTSAVECANCELLED
                case -0x7ffbfff3:
                  return "OLE_E_INVALIDRECT";  // OLE_E_INVALIDRECT
                }
              }
            }
            else if (error_code < -0x7ffbff95) {
              if (error_code == -0x7ffbff96) {
                return "DV_E_CLIPFORMAT";  // DV_E_CLIPFORMAT
              }
              if (error_code < -0x7ffbff9a) {
                if (error_code == -0x7ffbff9b) {
                  return "DV_E_DVTARGETDEVICE";  // DV_E_DVTARGETDEVICE
                }
                if (error_code == -0x7ffbfff1) {
                  return "OLE_E_INVALIDHWND";  // OLE_E_INVALIDHWND
                }
                if (error_code == -0x7ffbfff0) {
                  return "OLE_E_NOT_INPLACEACTIVE";  // OLE_E_NOT_INPLACEACTIVE
                }
                if (error_code == -0x7ffbffef) {
                  return "OLE_E_CANTCONVERT";  // OLE_E_CANTCONVERT
                }
                if (error_code == -0x7ffbffee) {
                  return "OLE_E_NOSTORAGE";  // OLE_E_NOSTORAGE
                }
                if (error_code == -0x7ffbff9c) {
                  return "DV_E_FORMATETC";  // DV_E_FORMATETC
                }
              }
              else {
                if (error_code == -0x7ffbff9a) {
                  return "DV_E_STGMEDIUM";  // DV_E_STGMEDIUM
                }
                if (error_code == -0x7ffbff99) {
                  return "DV_E_STATDATA";  // DV_E_STATDATA
                }
                if (error_code == -0x7ffbff98) {
                  return "DV_E_LINDEX";  // DV_E_LINDEX
                }
                if (error_code == -0x7ffbff97) {
                  return "DV_E_TYMED";  // DV_E_TYMED
                }
              }
            }
            else {
              if (error_code == -0x7ffbff95) {
                return "DV_E_DVASPECT";  // DV_E_DVASPECT
              }
              if (error_code == -0x7ffbff94) {
                return "DV_E_DVTARGETDEVICE_SIZE";  // DV_E_DVTARGETDEVICE_SIZE
              }
              if (error_code == -0x7ffbff93) {
                return "DV_E_NOIVIEWOBJECT";  // DV_E_NOIVIEWOBJECT
              }
              if (error_code == -0x7ffbff01) {
                return "OLE_E_LAST";  // OLE_E_LAST
              }
              if (error_code == -0x7ffbff00) {
                return "DRAGDROP_E_FIRST";  // DRAGDROP_E_FIRST
              }
              if (error_code == -0x7ffbfeff) {
                return "DRAGDROP_E_ALREADYREGISTERED";  // DRAGDROP_E_ALREADYREGISTERED
              }
              if (error_code == -0x7ffbfefe) {
                return "DRAGDROP_E_INVALIDHWND";  // DRAGDROP_E_INVALIDHWND
              }
              if (error_code == -0x7ffbfef1) {
                return "DRAGDROP_E_LAST";  // DRAGDROP_E_LAST
              }
              if (error_code == -0x7ffbfef0) {
                return "CLASSFACTORY_E_FIRST";  // CLASSFACTORY_E_FIRST
              }
            }
          }
          else {
            switch(error_code) {
            case -0x7ffbfeee:
              return "CLASS_E_NOTLICENSED";  // CLASS_E_NOTLICENSED
            case -0x7ffbfee1:
              return "CLASSFACTORY_E_LAST";  // CLASSFACTORY_E_LAST
            case -0x7ffbfee0:
              return "MARSHAL_E_FIRST";  // MARSHAL_E_FIRST
            case -0x7ffbfed1:
              return "MARSHAL_E_LAST";  // MARSHAL_E_LAST
            case -0x7ffbfed0:
              return "DATA_E_FIRST";  // DATA_E_FIRST
            case -0x7ffbfec1:
              return "DATA_E_LAST";  // DATA_E_LAST
            case -0x7ffbfec0:
              return "VIEW_E_FIRST";  // VIEW_E_FIRST
            case -0x7ffbfeb1:
              return "VIEW_E_LAST";  // VIEW_E_LAST
            case -0x7ffbfeb0:
              return "REGDB_E_FIRST";  // REGDB_E_FIRST
            case -0x7ffbfeaf:
              return "REGDB_E_WRITEREGDB";  // REGDB_E_WRITEREGDB
            case -0x7ffbfeae:
              return "REGDB_E_KEYMISSING";  // REGDB_E_KEYMISSING
            case -0x7ffbfead:
              return "REGDB_E_INVALIDVALUE";  // REGDB_E_INVALIDVALUE
            case -0x7ffbfeac:
              return "REGDB_E_CLASSNOTREG";  // REGDB_E_CLASSNOTREG
            case -0x7ffbfeab:
              return "REGDB_E_IIDNOTREG";  // REGDB_E_IIDNOTREG
            case -0x7ffbfeaa:
              return "REGDB_E_BADTHREADINGMODEL";  // REGDB_E_BADTHREADINGMODEL
            case -0x7ffbfea1:
              return "REGDB_E_LAST";  // REGDB_E_LAST
            case -0x7ffbfea0:
              return "CAT_E_FIRST";  // CAT_E_FIRST
            case -0x7ffbfe9f:
              return "CAT_E_LAST";  // CAT_E_LAST
            case -0x7ffbfe9c:
              return "CS_E_FIRST";  // CS_E_FIRST
            case -0x7ffbfe9b:
              return "CS_E_NOT_DELETABLE";  // CS_E_NOT_DELETABLE
            case -0x7ffbfe9a:
              return "CS_E_CLASS_NOTFOUND";  // CS_E_CLASS_NOTFOUND
            case -0x7ffbfe99:
              return "CS_E_INVALID_VERSION";  // CS_E_INVALID_VERSION
            case -0x7ffbfe98:
              return "CS_E_NO_CLASSSTORE";  // CS_E_NO_CLASSSTORE
            case -0x7ffbfe97:
              return "CS_E_OBJECT_NOTFOUND";  // CS_E_OBJECT_NOTFOUND
            case -0x7ffbfe96:
              return "CS_E_OBJECT_ALREADY_EXISTS";  // CS_E_OBJECT_ALREADY_EXISTS
            case -0x7ffbfe95:
              return "CS_E_INVALID_PATH";  // CS_E_INVALID_PATH
            case -0x7ffbfe94:
              return "CS_E_NETWORK_ERROR";  // CS_E_NETWORK_ERROR
            case -0x7ffbfe93:
              return "CS_E_ADMIN_LIMIT_EXCEEDED";  // CS_E_ADMIN_LIMIT_EXCEEDED
            case -0x7ffbfe92:
              return "CS_E_SCHEMA_MISMATCH";  // CS_E_SCHEMA_MISMATCH
            case -0x7ffbfe91:
              return "CS_E_LAST";  // CS_E_LAST
            case -0x7ffbfe90:
              return "CACHE_E_FIRST";  // CACHE_E_FIRST
            case -0x7ffbfe81:
              return "CACHE_E_LAST";  // CACHE_E_LAST
            case -0x7ffbfe80:
              return "OLEOBJ_E_FIRST";  // OLEOBJ_E_FIRST
            case -0x7ffbfe7f:
              return "OLEOBJ_E_INVALIDVERB";  // OLEOBJ_E_INVALIDVERB
            case -0x7ffbfe71:
              return "OLEOBJ_E_LAST";  // OLEOBJ_E_LAST
            case -0x7ffbfe70:
              return "CLIENTSITE_E_FIRST";  // CLIENTSITE_E_FIRST
            case -0x7ffbfe61:
              return "CLIENTSITE_E_LAST";  // CLIENTSITE_E_LAST
            case -0x7ffbfe60:
              return "INPLACE_E_NOTUNDOABLE";  // INPLACE_E_NOTUNDOABLE
            case -0x7ffbfe5f:
              return "INPLACE_E_NOTOOLSPACE";  // INPLACE_E_NOTOOLSPACE
            case -0x7ffbfe51:
              return "INPLACE_E_LAST";  // INPLACE_E_LAST
            case -0x7ffbfe50:
              return "ENUM_E_FIRST";  // ENUM_E_FIRST
            case -0x7ffbfe41:
              return "ENUM_E_LAST";  // ENUM_E_LAST
            case -0x7ffbfe40:
              return "CONVERT10_E_FIRST";  // CONVERT10_E_FIRST
            case -0x7ffbfe3f:
              return "CONVERT10_E_OLESTREAM_PUT";  // CONVERT10_E_OLESTREAM_PUT
            case -0x7ffbfe3e:
              return "CONVERT10_E_OLESTREAM_FMT";  // CONVERT10_E_OLESTREAM_FMT
            case -0x7ffbfe3d:
              return "CONVERT10_E_OLESTREAM_BITMAP_TO_DIB";  // CONVERT10_E_OLESTREAM_BITMAP_TO_DIB
            case -0x7ffbfe3c:
              return "CONVERT10_E_STG_FMT";  // CONVERT10_E_STG_FMT
            case -0x7ffbfe3b:
              return "CONVERT10_E_STG_NO_STD_STREAM";  // CONVERT10_E_STG_NO_STD_STREAM
            case -0x7ffbfe3a:
              return "CONVERT10_E_STG_DIB_TO_BITMAP";  // CONVERT10_E_STG_DIB_TO_BITMAP
            case -0x7ffbfe31:
              return "CONVERT10_E_LAST";  // CONVERT10_E_LAST
            case -0x7ffbfe30:
              return "CLIPBRD_E_FIRST";  // CLIPBRD_E_FIRST
            case -0x7ffbfe2f:
              return "CLIPBRD_E_CANT_EMPTY";  // CLIPBRD_E_CANT_EMPTY
            case -0x7ffbfe2e:
              return "CLIPBRD_E_CANT_SET";  // CLIPBRD_E_CANT_SET
            case -0x7ffbfe2d:
              return "CLIPBRD_E_BAD_DATA";  // CLIPBRD_E_BAD_DATA
            case -0x7ffbfe2c:
              return "CLIPBRD_E_CANT_CLOSE";  // CLIPBRD_E_CANT_CLOSE
            case -0x7ffbfe21:
              return "CLIPBRD_E_LAST";  // CLIPBRD_E_LAST
            case -0x7ffbfe20:
              return "MK_E_FIRST";  // MK_E_FIRST
            case -0x7ffbfe1f:
              return "MK_E_EXCEEDEDDEADLINE";  // MK_E_EXCEEDEDDEADLINE
            case -0x7ffbfe1e:
              return "MK_E_NEEDGENERIC";  // MK_E_NEEDGENERIC
            case -0x7ffbfe1d:
              return "MK_E_UNAVAILABLE";  // MK_E_UNAVAILABLE
            case -0x7ffbfe1c:
              return "MK_E_SYNTAX";  // MK_E_SYNTAX
            case -0x7ffbfe1b:
              return "MK_E_NOOBJECT";  // MK_E_NOOBJECT
            case -0x7ffbfe1a:
              return "MK_E_INVALIDEXTENSION";  // MK_E_INVALIDEXTENSION
            case -0x7ffbfe19:
              return "MK_E_INTERMEDIATEINTERFACENOTSUPPORTED";  // MK_E_INTERMEDIATEINTERFACENOTSUPPORTED
            case -0x7ffbfe18:
              return "MK_E_NOTBINDABLE";  // MK_E_NOTBINDABLE
            case -0x7ffbfe17:
              return "MK_E_NOTBOUND";  // MK_E_NOTBOUND
            case -0x7ffbfe16:
              return "MK_E_CANTOPENFILE";  // MK_E_CANTOPENFILE
            case -0x7ffbfe15:
              return "MK_E_MUSTBOTHERUSER";  // MK_E_MUSTBOTHERUSER
            case -0x7ffbfe14:
              return "MK_E_NOINVERSE";  // MK_E_NOINVERSE
            case -0x7ffbfe13:
              return "MK_E_NOSTORAGE";  // MK_E_NOSTORAGE
            case -0x7ffbfe12:
              return "MK_E_NOPREFIX";  // MK_E_NOPREFIX
            case -0x7ffbfe11:
              return "MK_E_LAST";  // MK_E_LAST
            case -0x7ffbfe10:
              return "CO_E_NOTINITIALIZED";  // CO_E_NOTINITIALIZED
            case -0x7ffbfe0f:
              return "CO_E_ALREADYINITIALIZED";  // CO_E_ALREADYINITIALIZED
            case -0x7ffbfe0e:
              return "CO_E_CANTDETERMINECLASS";  // CO_E_CANTDETERMINECLASS
            case -0x7ffbfe0d:
              return "CO_E_CLASSSTRING";  // CO_E_CLASSSTRING
            case -0x7ffbfe0c:
              return "CO_E_IIDSTRING";  // CO_E_IIDSTRING
            case -0x7ffbfe0b:
              return "CO_E_APPNOTFOUND";  // CO_E_APPNOTFOUND
            case -0x7ffbfe0a:
              return "CO_E_APPSINGLEUSE";  // CO_E_APPSINGLEUSE
            case -0x7ffbfe09:
              return "CO_E_ERRORINAPP";  // CO_E_ERRORINAPP
            case -0x7ffbfe08:
              return "CO_E_DLLNOTFOUND";  // CO_E_DLLNOTFOUND
            case -0x7ffbfe07:
              return "CO_E_ERRORINDLL";  // CO_E_ERRORINDLL
            case -0x7ffbfe06:
              return "CO_E_WRONGOSFORAPP";  // CO_E_WRONGOSFORAPP
            case -0x7ffbfe05:
              return "CO_E_OBJNOTREG";  // CO_E_OBJNOTREG
            case -0x7ffbfe04:
              return "CO_E_OBJISREG";  // CO_E_OBJISREG
            }
          }
        }
        else if (error_code < -0x7ffbfc0d) {
          if (error_code == -0x7ffbfc0e) {
            return "VFW_E_BAD_KEY";  // VFW_E_BAD_KEY
          }
          if (error_code + 0x7ffbfe02U < 0x108) {
            switch(video_switch[(int)(error_code + 0x7ffbfe02U)]) {
            case 0:
              return "CO_E_APPDIDNTREG";  // CO_E_APPDIDNTREG
            case 1:
              return "CO_E_RELEASED";  // CO_E_RELEASED
            case 2:
              return "DIERR_INSUFFICIENTPRIVS & VFW_E_INVALIDMEDIATYPE";  // DIERR_INSUFFICIENTPRIVS & VFW_E_INVALIDMEDIATYPE
            case 3:
              return "DIERR_DEVICEFULL & VFW_E_INVALIDSUBTYPE & DMO_E_INVALIDSTREAMINDEX";  // DIERR_DEVICEFULL & VFW_E_INVALIDSUBTYPE & DMO_E_INVALIDSTREAMINDEX
            case 4:
              return "DIERR_MOREDATA & VFW_E_NEED_OWNER & DMO_E_INVALIDTYPE";  // DIERR_MOREDATA & VFW_E_NEED_OWNER & DMO_E_INVALIDTYPE
            case 5:
              return "DIERR_NOTDOWNLOADED & VFW_E_ENUM_OUT_OF_SYNC & DMO_E_TYPE_NOT_SET";  // DIERR_NOTDOWNLOADED & VFW_E_ENUM_OUT_OF_SYNC & DMO_E_TYPE_NOT_SET
            case 6:
              return "DIERR_HASEFFECTS & VFW_E_ALREADY_CONNECTED & DMO_E_NOTACCEPTING";  // DIERR_HASEFFECTS & VFW_E_ALREADY_CONNECTED & DMO_E_NOTACCEPTING
            case 7:
              return "DIERR_NOTEXCLUSIVEACQUIRED & VFW_E_FILTER_ACTIVE & DMO_E_TYPE_NOT_ACCEPTED";  // DIERR_NOTEXCLUSIVEACQUIRED & VFW_E_FILTER_ACTIVE & DMO_E_TYPE_NOT_ACCEPTED
            case 8:
              return "DIERR_INCOMPLETEEFFECT & VFW_E_NO_TYPES & DMO_E_NO_MORE_ITEMS";  // DIERR_INCOMPLETEEFFECT & VFW_E_NO_TYPES & DMO_E_NO_MORE_ITEMS
            case 9:
              return "DIERR_NOTBUFFERED & VFW_E_NO_ACCEPTABLE_TYPES";  // DIERR_NOTBUFFERED & VFW_E_NO_ACCEPTABLE_TYPES
            case 10:
              return "DIERR_EFFECTPLAYING & VFW_E_INVALID_DIRECTION";  // DIERR_EFFECTPLAYING & VFW_E_INVALID_DIRECTION
            case 0xb:
              return "DIERR_UNPLUGGED & VFW_E_NOT_CONNECTED";  // DIERR_UNPLUGGED & VFW_E_NOT_CONNECTED
            case 0xc:
              return "DIERR_REPORTFULL & VFW_E_NO_ALLOCATOR";  // DIERR_REPORTFULL & VFW_E_NO_ALLOCATOR
            case 0xd:
              return "DIERR_MAPFILEFAIL & VFW_E_RUNTIME_ERROR";  // DIERR_MAPFILEFAIL & VFW_E_RUNTIME_ERROR
            case 0xe:
              return "VFW_E_BUFFER_NOTSET";  // VFW_E_BUFFER_NOTSET
            case 0xf:
              return "VFW_E_BUFFER_OVERFLOW";  // VFW_E_BUFFER_OVERFLOW
            case 0x10:
              return "VFW_E_BADALIGN";  // VFW_E_BADALIGN
            case 0x11:
              return "VFW_E_ALREADY_COMMITTED";  // VFW_E_ALREADY_COMMITTED
            case 0x12:
              return "VFW_E_BUFFERS_OUTSTANDING";  // VFW_E_BUFFERS_OUTSTANDING
            case 0x13:
              return "VFW_E_NOT_COMMITTED";  // VFW_E_NOT_COMMITTED
            case 0x14:
              return "VFW_E_SIZENOTSET";  // VFW_E_SIZENOTSET
            case 0x15:
              return "VFW_E_NO_CLOCK";  // VFW_E_NO_CLOCK
            case 0x16:
              return "VFW_E_NO_SINK";  // VFW_E_NO_SINK
            case 0x17:
              return "VFW_E_NO_INTERFACE";  // VFW_E_NO_INTERFACE
            case 0x18:
              return "VFW_E_NOT_FOUND";  // VFW_E_NOT_FOUND
            case 0x19:
              return "VFW_E_CANNOT_CONNECT";  // VFW_E_CANNOT_CONNECT
            case 0x1a:
              return "VFW_E_CANNOT_RENDER";  // VFW_E_CANNOT_RENDER
            case 0x1b:
              return "VFW_E_CHANGING_FORMAT";  // VFW_E_CHANGING_FORMAT
            case 0x1c:
              return "VFW_E_NO_COLOR_KEY_SET";  // VFW_E_NO_COLOR_KEY_SET
            case 0x1d:
              return "VFW_E_NOT_OVERLAY_CONNECTION";  // VFW_E_NOT_OVERLAY_CONNECTION
            case 0x1e:
              return "VFW_E_NOT_SAMPLE_CONNECTION";  // VFW_E_NOT_SAMPLE_CONNECTION
            case 0x1f:
              return "VFW_E_PALETTE_SET";  // VFW_E_PALETTE_SET
            case 0x20:
              return "VFW_E_COLOR_KEY_SET";  // VFW_E_COLOR_KEY_SET
            case 0x21:
              return "VFW_E_NO_COLOR_KEY_FOUND";  // VFW_E_NO_COLOR_KEY_FOUND
            case 0x22:
              return "VFW_E_NO_PALETTE_AVAILABLE";  // VFW_E_NO_PALETTE_AVAILABLE
            case 0x23:
              return "VFW_E_NO_DISPLAY_PALETTE";  // VFW_E_NO_DISPLAY_PALETTE
            case 0x24:
              return "VFW_E_TOO_MANY_COLORS";  // VFW_E_TOO_MANY_COLORS
            case 0x25:
              return "VFW_E_STATE_CHANGED";  // VFW_E_STATE_CHANGED
            case 0x26:
              return "VFW_E_NOT_STOPPED";  // VFW_E_NOT_STOPPED
            case 0x27:
              return "VFW_E_NOT_PAUSED";  // VFW_E_NOT_PAUSED
            case 0x28:
              return "VFW_E_NOT_RUNNING";  // VFW_E_NOT_RUNNING
            case 0x29:
              return "VFW_E_WRONG_STATE";  // VFW_E_WRONG_STATE
            case 0x2a:
              return "VFW_E_START_TIME_AFTER_END";  // VFW_E_START_TIME_AFTER_END
            case 0x2b:
              return "VFW_E_INVALID_RECT";  // VFW_E_INVALID_RECT
            case 0x2c:
              return "VFW_E_TYPE_NOT_ACCEPTED";  // VFW_E_TYPE_NOT_ACCEPTED
            case 0x2d:
              return "VFW_E_SAMPLE_REJECTED";  // VFW_E_SAMPLE_REJECTED
            case 0x2e:
              return "VFW_E_SAMPLE_REJECTED_EOS";  // VFW_E_SAMPLE_REJECTED_EOS
            case 0x2f:
              return "VFW_E_DUPLICATE_NAME";  // VFW_E_DUPLICATE_NAME
            case 0x30:
              return "VFW_E_TIMEOUT";  // VFW_E_TIMEOUT
            case 0x31:
              return "VFW_E_INVALID_FILE_FORMAT";  // VFW_E_INVALID_FILE_FORMAT
            case 0x32:
              return "VFW_E_ENUM_OUT_OF_RANGE";  // VFW_E_ENUM_OUT_OF_RANGE
            case 0x33:
              return "VFW_E_CIRCULAR_GRAPH";  // VFW_E_CIRCULAR_GRAPH
            case 0x34:
              return "VFW_E_NOT_ALLOWED_TO_SAVE";  // VFW_E_NOT_ALLOWED_TO_SAVE
            case 0x35:
              return "VFW_E_TIME_ALREADY_PASSED";  // VFW_E_TIME_ALREADY_PASSED
            case 0x36:
              return "VFW_E_ALREADY_CANCELLED";  // VFW_E_ALREADY_CANCELLED
            case 0x37:
              return "VFW_E_CORRUPT_GRAPH_FILE";  // VFW_E_CORRUPT_GRAPH_FILE
            case 0x38:
              return "VFW_E_ADVISE_ALREADY_SET";  // VFW_E_ADVISE_ALREADY_SET
            case 0x39:
              return "VFW_E_NO_MODEX_AVAILABLE";  // VFW_E_NO_MODEX_AVAILABLE
            case 0x3a:
              return "VFW_E_NO_ADVISE_SET";  // VFW_E_NO_ADVISE_SET
            case 0x3b:
              return "VFW_E_NO_FULLSCREEN";  // VFW_E_NO_FULLSCREEN
            case 0x3c:
              return "VFW_E_IN_FULLSCREEN_MODE";  // VFW_E_IN_FULLSCREEN_MODE
            case 0x3d:
              return "VFW_E_UNKNOWN_FILE_TYPE";  // VFW_E_UNKNOWN_FILE_TYPE
            case 0x3e:
              return "VFW_E_CANNOT_LOAD_SOURCE_FILTER";  // VFW_E_CANNOT_LOAD_SOURCE_FILTER
            case 0x3f:
              return "VFW_E_FILE_TOO_SHORT";  // VFW_E_FILE_TOO_SHORT
            case 0x40:
              return "VFW_E_INVALID_FILE_VERSION";  // VFW_E_INVALID_FILE_VERSION
            case 0x41:
              return "VFW_E_INVALID_CLSID";  // VFW_E_INVALID_CLSID
            case 0x42:
              return "VFW_E_INVALID_MEDIA_TYPE";  // VFW_E_INVALID_MEDIA_TYPE
            case 0x43:
              return "VFW_E_SAMPLE_TIME_NOT_SET";  // VFW_E_SAMPLE_TIME_NOT_SET
            case 0x44:
              return "VFW_E_MEDIA_TIME_NOT_SET";  // VFW_E_MEDIA_TIME_NOT_SET
            case 0x45:
              return "VFW_E_NO_TIME_FORMAT_SET";  // VFW_E_NO_TIME_FORMAT_SET
            case 0x46:
              return "VFW_E_MONO_AUDIO_HW";  // VFW_E_MONO_AUDIO_HW
            case 0x47:
              return "VFW_E_NO_DECOMPRESSOR";  // VFW_E_NO_DECOMPRESSOR
            case 0x48:
              return "VFW_E_NO_AUDIO_HARDWARE";  // VFW_E_NO_AUDIO_HARDWARE
            case 0x49:
              return "VFW_E_RPZA";  // VFW_E_RPZA
            case 0x4a:
              return "VFW_E_PROCESSOR_NOT_SUITABLE";  // VFW_E_PROCESSOR_NOT_SUITABLE
            case 0x4b:
              return "VFW_E_UNSUPPORTED_AUDIO";  // VFW_E_UNSUPPORTED_AUDIO
            case 0x4c:
              return "VFW_E_UNSUPPORTED_VIDEO";  // VFW_E_UNSUPPORTED_VIDEO
            case 0x4d:
              return "VFW_E_MPEG_NOT_CONSTRAINED";  // VFW_E_MPEG_NOT_CONSTRAINED
            case 0x4e:
              return "VFW_E_NOT_IN_GRAPH";  // VFW_E_NOT_IN_GRAPH
            case 0x4f:
              return "VFW_E_NO_TIME_FORMAT";  // VFW_E_NO_TIME_FORMAT
            case 0x50:
              return "VFW_E_READ_ONLY";  // VFW_E_READ_ONLY
            case 0x51:
              return "VFW_E_BUFFER_UNDERFLOW";  // VFW_E_BUFFER_UNDERFLOW
            case 0x52:
              return "VFW_E_UNSUPPORTED_STREAM";  // VFW_E_UNSUPPORTED_STREAM
            case 0x53:
              return "VFW_E_NO_TRANSPORT";  // VFW_E_NO_TRANSPORT
            case 0x54:
              return "VFW_E_BAD_VIDEOCD";  // VFW_E_BAD_VIDEOCD
            case 0x55:
              return "VFW_E_OUT_OF_VIDEO_MEMORY";  // VFW_E_OUT_OF_VIDEO_MEMORY
            case 0x56:
              return "VFW_E_VP_NEGOTIATION_FAILED";  // VFW_E_VP_NEGOTIATION_FAILED
            case 0x57:
              return "VFW_E_DDRAW_CAPS_NOT_SUITABLE";  // VFW_E_DDRAW_CAPS_NOT_SUITABLE
            case 0x58:
              return "VFW_E_NO_VP_HARDWARE";  // VFW_E_NO_VP_HARDWARE
            case 0x59:
              return "VFW_E_NO_CAPTURE_HARDWARE";  // VFW_E_NO_CAPTURE_HARDWARE
            case 0x5a:
              return "VFW_E_DVD_OPERATION_INHIBITED";  // VFW_E_DVD_OPERATION_INHIBITED
            case 0x5b:
              return "VFW_E_DVD_INVALIDDOMAIN";  // VFW_E_DVD_INVALIDDOMAIN
            case 0x5c:
              return "VFW_E_DVD_NO_BUTTON";  // VFW_E_DVD_NO_BUTTON
            case 0x5d:
              return "VFW_E_DVD_GRAPHNOTREADY";  // VFW_E_DVD_GRAPHNOTREADY
            case 0x5e:
              return "VFW_E_DVD_RENDERFAIL";  // VFW_E_DVD_RENDERFAIL
            case 0x5f:
              return "VFW_E_DVD_DECNOTENOUGH";  // VFW_E_DVD_DECNOTENOUGH
            case 0x60:
              return "VFW_E_DDRAW_VERSION_NOT_SUITABLE";  // VFW_E_DDRAW_VERSION_NOT_SUITABLE
            case 0x61:
              return "VFW_E_COPYPROT_FAILED";  // VFW_E_COPYPROT_FAILED
            case 0x62:
              return "VFW_E_TIME_EXPIRED";  // VFW_E_TIME_EXPIRED
            case 99:
              return "VFW_E_DVD_WRONG_SPEED";  // VFW_E_DVD_WRONG_SPEED
            case 100:
              return "VFW_E_DVD_MENU_DOES_NOT_EXIST";  // VFW_E_DVD_MENU_DOES_NOT_EXIST
            case 0x65:
              return "VFW_E_DVD_CMD_CANCELLED";  // VFW_E_DVD_CMD_CANCELLED
            case 0x66:
              return "VFW_E_DVD_STATE_WRONG_VERSION";  // VFW_E_DVD_STATE_WRONG_VERSION
            case 0x67:
              return "VFW_E_DVD_STATE_CORRUPT";  // VFW_E_DVD_STATE_CORRUPT
            case 0x68:
              return "VFW_E_DVD_STATE_WRONG_DISC";  // VFW_E_DVD_STATE_WRONG_DISC
            case 0x69:
              return "VFW_E_DVD_INCOMPATIBLE_REGION";  // VFW_E_DVD_INCOMPATIBLE_REGION
            case 0x6a:
              return "VFW_E_DVD_NO_ATTRIBUTES";  // VFW_E_DVD_NO_ATTRIBUTES
            case 0x6b:
              return "VFW_E_DVD_NO_GOUP_PGC";  // VFW_E_DVD_NO_GOUP_PGC
            case 0x6c:
              return "VFW_E_DVD_LOW_PARENTAL_LEVEL";  // VFW_E_DVD_LOW_PARENTAL_LEVEL
            case 0x6d:
              return "VFW_E_DVD_NOT_IN_KARAOKE_MODE";  // VFW_E_DVD_NOT_IN_KARAOKE_MODE
            case 0x6e:
              return "VFW_E_FRAME_STEP_UNSUPPORTED";  // VFW_E_FRAME_STEP_UNSUPPORTED
            case 0x6f:
              return "VFW_E_DVD_STREAM_DISABLED";  // VFW_E_DVD_STREAM_DISABLED
            case 0x70:
              return "VFW_E_DVD_TITLE_UNKNOWN";  // VFW_E_DVD_TITLE_UNKNOWN
            case 0x71:
              return "VFW_E_DVD_INVALID_DISC";  // VFW_E_DVD_INVALID_DISC
            case 0x72:
              return "VFW_E_DVD_NO_RESUME_INFORMATION";  // VFW_E_DVD_NO_RESUME_INFORMATION
            case 0x73:
              return "VFW_E_PIN_ALREADY_BLOCKED_ON_THIS_THREAD";  // VFW_E_PIN_ALREADY_BLOCKED_ON_THIS_THREAD
            case 0x74:
              return "VFW_E_PIN_ALREADY_BLOCKED";  // VFW_E_PIN_ALREADY_BLOCKED
            case 0x75:
              return "VFW_E_CERTIFICATION_FAILURE";  // VFW_E_CERTIFICATION_FAILURE
            case 0x76:
              return "DIERR_DRIVERFIRST";  // DIERR_DRIVERFIRST
            case 0x77:
              return "DIERR_DRIVERFIRST+1";  // DIERR_DRIVERFIRST+1
            case 0x78:
              return "DIERR_DRIVERFIRST+2";  // DIERR_DRIVERFIRST+2
            case 0x79:
              return "DIERR_DRIVERFIRST+3";  // DIERR_DRIVERFIRST+3
            case 0x7a:
              return "DIERR_DRIVERFIRST+4";  // DIERR_DRIVERFIRST+4
            case 0x7b:
              return "DIERR_DRIVERFIRST+5";  // DIERR_DRIVERFIRST+5
            }
          }
        }
        else if (error_code < -0x7ffbeffe) {
          if (error_code == -0x7ffbefff) {
            return "WBEM_E_FAILED";  // WBEM_E_FAILED
          }
          switch(error_code) {
          case -0x7ffbfc01:
            return "DIERR_DRIVERLAST";  // DIERR_DRIVERLAST
          case -0x7ffbfc00:
            return "DIERR_INVALIDCLASSINSTALLER";  // DIERR_INVALIDCLASSINSTALLER
          case -0x7ffbfbff:
            return "DIERR_CANCELLED & MS_E_SAMPLEALLOC";  // DIERR_CANCELLED & MS_E_SAMPLEALLOC
          case -0x7ffbfbfe:
            return "DIERR_BADINF & MS_E_PURPOSEID";  // DIERR_BADINF & MS_E_PURPOSEID
          case -0x7ffbfbfd:
            return "MS_E_NOSTREAM";  // MS_E_NOSTREAM
          case -0x7ffbfbfc:
            return "MS_E_NOSEEKING";  // MS_E_NOSEEKING
          case -0x7ffbfbfb:
            return "MS_E_INCOMPATIBLE";  // MS_E_INCOMPATIBLE
          case -0x7ffbfbfa:
            return "MS_E_BUSY";  // MS_E_BUSY
          case -0x7ffbfbf9:
            return "MS_E_NOTINIT";  // MS_E_NOTINIT
          case -0x7ffbfbf8:
            return "MS_E_SOURCEALREADYDEFINED";  // MS_E_SOURCEALREADYDEFINED
          case -0x7ffbfbf7:
            return "MS_E_INVALIDSTREAMTYPE";  // MS_E_INVALIDSTREAMTYPE
          case -0x7ffbfbf6:
            return "MS_E_NOTRUNNING";  // MS_E_NOTRUNNING
          }
        }
        else if (error_code < -0x7ffbecf6) {
          if (error_code == -0x7ffbecf7) {
            return "SCHED_E_TRIGGER_NOT_FOUND";  // SCHED_E_TRIGGER_NOT_FOUND
          }
          switch(error_code) {
          case -0x7ffbeffe:
            return "WBEM_E_NOT_FOUND";  // WBEM_E_NOT_FOUND
          case -0x7ffbeffd:
            return "WBEM_E_ACCESS_DENIED";  // WBEM_E_ACCESS_DENIED
          case -0x7ffbeffc:
            return "WBEM_E_PROVIDER_FAILURE";  // WBEM_E_PROVIDER_FAILURE
          case -0x7ffbeffb:
            return "WBEM_E_TYPE_MISMATCH";  // WBEM_E_TYPE_MISMATCH
          case -0x7ffbeffa:
            return "WBEM_E_OUT_OF_MEMORY";  // WBEM_E_OUT_OF_MEMORY
          case -0x7ffbeff9:
            return "WBEM_E_INVALID_CONTEXT";  // WBEM_E_INVALID_CONTEXT
          case -0x7ffbeff8:
            return "WBEM_E_INVALID_PARAMETER";  // WBEM_E_INVALID_PARAMETER
          case -0x7ffbeff7:
            return "WBEM_E_NOT_AVAILABLE";  // WBEM_E_NOT_AVAILABLE
          case -0x7ffbeff6:
            return "WBEM_E_CRITICAL_ERROR";  // WBEM_E_CRITICAL_ERROR
          case -0x7ffbeff5:
            return "WBEM_E_INVALID_STREAM";  // WBEM_E_INVALID_STREAM
          case -0x7ffbeff4:
            return "WBEM_E_NOT_SUPPORTED";  // WBEM_E_NOT_SUPPORTED
          case -0x7ffbeff3:
            return "WBEM_E_INVALID_SUPERCLASS";  // WBEM_E_INVALID_SUPERCLASS
          case -0x7ffbeff2:
            return "WBEM_E_INVALID_NAMESPACE";  // WBEM_E_INVALID_NAMESPACE
          case -0x7ffbeff1:
            return "WBEM_E_INVALID_OBJECT";  // WBEM_E_INVALID_OBJECT
          case -0x7ffbeff0:
            return "WBEM_E_INVALID_CLASS";  // WBEM_E_INVALID_CLASS
          case -0x7ffbefef:
            return "WBEM_E_PROVIDER_NOT_FOUND";  // WBEM_E_PROVIDER_NOT_FOUND
          case -0x7ffbefee:
            return "WBEM_E_INVALID_PROVIDER_REGISTRATION";  // WBEM_E_INVALID_PROVIDER_REGISTRATION
          case -0x7ffbefed:
            return "WBEM_E_PROVIDER_LOAD_FAILURE";  // WBEM_E_PROVIDER_LOAD_FAILURE
          case -0x7ffbefec:
            return "WBEM_E_INITIALIZATION_FAILURE";  // WBEM_E_INITIALIZATION_FAILURE
          case -0x7ffbefeb:
            return "WBEM_E_TRANSPORT_FAILURE";  // WBEM_E_TRANSPORT_FAILURE
          case -0x7ffbefea:
            return "WBEM_E_INVALID_OPERATION";  // WBEM_E_INVALID_OPERATION
          case -0x7ffbefe9:
            return "WBEM_E_INVALID_QUERY";  // WBEM_E_INVALID_QUERY
          case -0x7ffbefe8:
            return "WBEM_E_INVALID_QUERY_TYPE";  // WBEM_E_INVALID_QUERY_TYPE
          case -0x7ffbefe7:
            return "WBEM_E_ALREADY_EXISTS";  // WBEM_E_ALREADY_EXISTS
          case -0x7ffbefe6:
            return "WBEM_E_OVERRIDE_NOT_ALLOWED";  // WBEM_E_OVERRIDE_NOT_ALLOWED
          case -0x7ffbefe5:
            return "WBEM_E_PROPAGATED_QUALIFIER";  // WBEM_E_PROPAGATED_QUALIFIER
          case -0x7ffbefe4:
            return "WBEM_E_PROPAGATED_PROPERTY";  // WBEM_E_PROPAGATED_PROPERTY
          case -0x7ffbefe3:
            return "WBEM_E_UNEXPECTED";  // WBEM_E_UNEXPECTED
          case -0x7ffbefe2:
            return "WBEM_E_ILLEGAL_OPERATION";  // WBEM_E_ILLEGAL_OPERATION
          case -0x7ffbefe1:
            return "WBEM_E_CANNOT_BE_KEY";  // WBEM_E_CANNOT_BE_KEY
          case -0x7ffbefe0:
            return "WBEM_E_INCOMPLETE_CLASS";  // WBEM_E_INCOMPLETE_CLASS
          case -0x7ffbefdf:
            return "WBEM_E_INVALID_SYNTAX";  // WBEM_E_INVALID_SYNTAX
          case -0x7ffbefde:
            return "WBEM_E_NONDECORATED_OBJECT";  // WBEM_E_NONDECORATED_OBJECT
          case -0x7ffbefdd:
            return "WBEM_E_READ_ONLY";  // WBEM_E_READ_ONLY
          case -0x7ffbefdc:
            return "WBEM_E_PROVIDER_NOT_CAPABLE";  // WBEM_E_PROVIDER_NOT_CAPABLE
          case -0x7ffbefdb:
            return "WBEM_E_CLASS_HAS_CHILDREN";  // WBEM_E_CLASS_HAS_CHILDREN
          case -0x7ffbefda:
            return "WBEM_E_CLASS_HAS_INSTANCES";  // WBEM_E_CLASS_HAS_INSTANCES
          case -0x7ffbefd9:
            return "WBEM_E_QUERY_NOT_IMPLEMENTED";  // WBEM_E_QUERY_NOT_IMPLEMENTED
          case -0x7ffbefd8:
            return "WBEM_E_ILLEGAL_NULL";  // WBEM_E_ILLEGAL_NULL
          case -0x7ffbefd7:
            return "WBEM_E_INVALID_QUALIFIER_TYPE";  // WBEM_E_INVALID_QUALIFIER_TYPE
          case -0x7ffbefd6:
            return "WBEM_E_INVALID_PROPERTY_TYPE";  // WBEM_E_INVALID_PROPERTY_TYPE
          case -0x7ffbefd5:
            return "WBEM_E_VALUE_OUT_OF_RANGE";  // WBEM_E_VALUE_OUT_OF_RANGE
          case -0x7ffbefd4:
            return "WBEM_E_CANNOT_BE_SINGLETON";  // WBEM_E_CANNOT_BE_SINGLETON
          case -0x7ffbefd3:
            return "WBEM_E_INVALID_CIM_TYPE";  // WBEM_E_INVALID_CIM_TYPE
          case -0x7ffbefd2:
            return "WBEM_E_INVALID_METHOD";  // WBEM_E_INVALID_METHOD
          case -0x7ffbefd1:
            return "WBEM_E_INVALID_METHOD_PARAMETERS";  // WBEM_E_INVALID_METHOD_PARAMETERS
          case -0x7ffbefd0:
            return "WBEM_E_SYSTEM_PROPERTY";  // WBEM_E_SYSTEM_PROPERTY
          case -0x7ffbefcf:
            return "WBEM_E_INVALID_PROPERTY";  // WBEM_E_INVALID_PROPERTY
          case -0x7ffbefce:
            return "WBEM_E_CALL_CANCELLED";  // WBEM_E_CALL_CANCELLED
          case -0x7ffbefcd:
            return "WBEM_E_SHUTTING_DOWN";  // WBEM_E_SHUTTING_DOWN
          case -0x7ffbefcc:
            return "WBEM_E_PROPAGATED_METHOD";  // WBEM_E_PROPAGATED_METHOD
          case -0x7ffbefcb:
            return "WBEM_E_UNSUPPORTED_PARAMETER";  // WBEM_E_UNSUPPORTED_PARAMETER
          case -0x7ffbefca:
            return "WBEM_E_MISSING_PARAMETER_ID";  // WBEM_E_MISSING_PARAMETER_ID
          case -0x7ffbefc9:
            return "WBEM_E_INVALID_PARAMETER_ID";  // WBEM_E_INVALID_PARAMETER_ID
          case -0x7ffbefc8:
            return "WBEM_E_NONCONSECUTIVE_PARAMETER_IDS";  // WBEM_E_NONCONSECUTIVE_PARAMETER_IDS
          case -0x7ffbefc7:
            return "WBEM_E_PARAMETER_ID_ON_RETVAL";  // WBEM_E_PARAMETER_ID_ON_RETVAL
          case -0x7ffbefc6:
            return "WBEM_E_INVALID_OBJECT_PATH";  // WBEM_E_INVALID_OBJECT_PATH
          case -0x7ffbefc5:
            return "WBEM_E_OUT_OF_DISK_SPACE";  // WBEM_E_OUT_OF_DISK_SPACE
          case -0x7ffbefc4:
            return "WBEM_E_BUFFER_TOO_SMALL";  // WBEM_E_BUFFER_TOO_SMALL
          case -0x7ffbefc3:
            return "WBEM_E_UNSUPPORTED_PUT_EXTENSION";  // WBEM_E_UNSUPPORTED_PUT_EXTENSION
          case -0x7ffbefc2:
            return "WBEM_E_UNKNOWN_OBJECT_TYPE";  // WBEM_E_UNKNOWN_OBJECT_TYPE
          case -0x7ffbefc1:
            return "WBEM_E_UNKNOWN_PACKET_TYPE";  // WBEM_E_UNKNOWN_PACKET_TYPE
          case -0x7ffbefc0:
            return "WBEM_E_MARSHAL_VERSION_MISMATCH";  // WBEM_E_MARSHAL_VERSION_MISMATCH
          case -0x7ffbefbf:
            return "WBEM_E_MARSHAL_INVALID_SIGNATURE";  // WBEM_E_MARSHAL_INVALID_SIGNATURE
          case -0x7ffbefbe:
            return "WBEM_E_INVALID_QUALIFIER";  // WBEM_E_INVALID_QUALIFIER
          case -0x7ffbefbd:
            return "WBEM_E_INVALID_DUPLICATE_PARAMETER";  // WBEM_E_INVALID_DUPLICATE_PARAMETER
          case -0x7ffbefbc:
            return "WBEM_E_TOO_MUCH_DATA";  // WBEM_E_TOO_MUCH_DATA
          case -0x7ffbefbb:
            return "WBEM_E_SERVER_TOO_BUSY";  // WBEM_E_SERVER_TOO_BUSY
          case -0x7ffbefba:
            return "WBEM_E_INVALID_FLAVOR";  // WBEM_E_INVALID_FLAVOR
          case -0x7ffbefb9:
            return "WBEM_E_CIRCULAR_REFERENCE";  // WBEM_E_CIRCULAR_REFERENCE
          case -0x7ffbefb8:
            return "WBEM_E_UNSUPPORTED_CLASS_UPDATE";  // WBEM_E_UNSUPPORTED_CLASS_UPDATE
          case -0x7ffbefb7:
            return "WBEM_E_CANNOT_CHANGE_KEY_INHERITANCE";  // WBEM_E_CANNOT_CHANGE_KEY_INHERITANCE
          case -0x7ffbefb0:
            return "WBEM_E_CANNOT_CHANGE_INDEX_INHERITANCE";  // WBEM_E_CANNOT_CHANGE_INDEX_INHERITANCE
          case -0x7ffbefaf:
            return "WBEM_E_TOO_MANY_PROPERTIES";  // WBEM_E_TOO_MANY_PROPERTIES
          case -0x7ffbefae:
            return "WBEM_E_UPDATE_TYPE_MISMATCH";  // WBEM_E_UPDATE_TYPE_MISMATCH
          case -0x7ffbefad:
            return "WBEM_E_UPDATE_OVERRIDE_NOT_ALLOWED";  // WBEM_E_UPDATE_OVERRIDE_NOT_ALLOWED
          case -0x7ffbefac:
            return "WBEM_E_UPDATE_PROPAGATED_METHOD";  // WBEM_E_UPDATE_PROPAGATED_METHOD
          case -0x7ffbefab:
            return "WBEM_E_METHOD_NOT_IMPLEMENTED";  // WBEM_E_METHOD_NOT_IMPLEMENTED
          case -0x7ffbefaa:
            return "WBEM_E_METHOD_DISABLED";  // WBEM_E_METHOD_DISABLED
          case -0x7ffbefa9:
            return "WBEM_E_REFRESHER_BUSY";  // WBEM_E_REFRESHER_BUSY
          case -0x7ffbefa8:
            return "WBEM_E_UNPARSABLE_QUERY";  // WBEM_E_UNPARSABLE_QUERY
          case -0x7ffbefa7:
            return "WBEM_E_NOT_EVENT_CLASS";  // WBEM_E_NOT_EVENT_CLASS
          case -0x7ffbefa6:
            return "WBEM_E_MISSING_GROUP_WITHIN";  // WBEM_E_MISSING_GROUP_WITHIN
          case -0x7ffbefa5:
            return "WBEM_E_MISSING_AGGREGATION_LIST";  // WBEM_E_MISSING_AGGREGATION_LIST
          case -0x7ffbefa4:
            return "WBEM_E_PROPERTY_NOT_AN_OBJECT";  // WBEM_E_PROPERTY_NOT_AN_OBJECT
          case -0x7ffbefa3:
            return "WBEM_E_AGGREGATING_BY_OBJECT";  // WBEM_E_AGGREGATING_BY_OBJECT
          case -0x7ffbefa1:
            return "WBEM_E_UNINTERPRETABLE_PROVIDER_QUERY";  // WBEM_E_UNINTERPRETABLE_PROVIDER_QUERY
          case -0x7ffbefa0:
            return "WBEM_E_BACKUP_RESTORE_WINMGMT_RUNNING";  // WBEM_E_BACKUP_RESTORE_WINMGMT_RUNNING
          case -0x7ffbef9f:
            return "WBEM_E_QUEUE_OVERFLOW";  // WBEM_E_QUEUE_OVERFLOW
          case -0x7ffbef9e:
            return "WBEM_E_PRIVILEGE_NOT_HELD";  // WBEM_E_PRIVILEGE_NOT_HELD
          case -0x7ffbef9d:
            return "WBEM_E_INVALID_OPERATOR";  // WBEM_E_INVALID_OPERATOR
          case -0x7ffbef9c:
            return "WBEM_E_LOCAL_CREDENTIALS";  // WBEM_E_LOCAL_CREDENTIALS
          case -0x7ffbef9b:
            return "WBEM_E_CANNOT_BE_ABSTRACT";  // WBEM_E_CANNOT_BE_ABSTRACT
          case -0x7ffbef9a:
            return "WBEM_E_AMENDED_OBJECT";  // WBEM_E_AMENDED_OBJECT
          case -0x7ffbef99:
            return "WBEM_E_CLIENT_TOO_SLOW";  // WBEM_E_CLIENT_TOO_SLOW
          case -0x7ffbef98:
            return "WBEM_E_NULL_SECURITY_DESCRIPTOR";  // WBEM_E_NULL_SECURITY_DESCRIPTOR
          case -0x7ffbef97:
            return "WBEM_E_TIMED_OUT";  // WBEM_E_TIMED_OUT
          case -0x7ffbef96:
            return "WBEM_E_INVALID_ASSOCIATION";  // WBEM_E_INVALID_ASSOCIATION
          case -0x7ffbef95:
            return "WBEM_E_AMBIGUOUS_OPERATION";  // WBEM_E_AMBIGUOUS_OPERATION
          case -0x7ffbef94:
            return "WBEM_E_QUOTA_VIOLATION";  // WBEM_E_QUOTA_VIOLATION
          case -0x7ffbef93:
            return "WBEM_E_RESERVED_001";  // WBEM_E_RESERVED_001
          case -0x7ffbef92:
            return "WBEM_E_RESERVED_002";  // WBEM_E_RESERVED_002
          case -0x7ffbef91:
            return "WBEM_E_UNSUPPORTED_LOCALE";  // WBEM_E_UNSUPPORTED_LOCALE
          case -0x7ffbef90:
            return "WBEM_E_HANDLE_OUT_OF_DATE";  // WBEM_E_HANDLE_OUT_OF_DATE
          case -0x7ffbef8f:
            return "WBEM_E_CONNECTION_FAILED";  // WBEM_E_CONNECTION_FAILED
          case -0x7ffbef8e:
            return "WBEM_E_INVALID_HANDLE_REQUEST";  // WBEM_E_INVALID_HANDLE_REQUEST
          case -0x7ffbef8d:
            return "WBEM_E_PROPERTY_NAME_TOO_WIDE";  // WBEM_E_PROPERTY_NAME_TOO_WIDE
          case -0x7ffbef8c:
            return "WBEM_E_CLASS_NAME_TOO_WIDE";  // WBEM_E_CLASS_NAME_TOO_WIDE
          case -0x7ffbef8b:
            return "WBEM_E_METHOD_NAME_TOO_WIDE";  // WBEM_E_METHOD_NAME_TOO_WIDE
          case -0x7ffbef8a:
            return "WBEM_E_QUALIFIER_NAME_TOO_WIDE";  // WBEM_E_QUALIFIER_NAME_TOO_WIDE
          case -0x7ffbef89:
            return "WBEM_E_RERUN_COMMAND";  // WBEM_E_RERUN_COMMAND
          case -0x7ffbef88:
            return "WBEM_E_DATABASE_VER_MISMATCH";  // WBEM_E_DATABASE_VER_MISMATCH
          case -0x7ffbef87:
            return "WBEM_E_VETO_DELETE";  // WBEM_E_VETO_DELETE
          case -0x7ffbef86:
            return "WBEM_E_VETO_PUT";  // WBEM_E_VETO_PUT
          case -0x7ffbef80:
            return "WBEM_E_INVALID_LOCALE";  // WBEM_E_INVALID_LOCALE
          case -0x7ffbef7f:
            return "WBEM_E_PROVIDER_SUSPENDED";  // WBEM_E_PROVIDER_SUSPENDED
          case -0x7ffbef7e:
            return "WBEM_E_SYNCHRONIZATION_REQUIRED";  // WBEM_E_SYNCHRONIZATION_REQUIRED
          case -0x7ffbef7d:
            return "WBEM_E_NO_SCHEMA";  // WBEM_E_NO_SCHEMA
          case -0x7ffbef7c:
            return "WBEM_E_PROVIDER_ALREADY_REGISTERED";  // WBEM_E_PROVIDER_ALREADY_REGISTERED
          case -0x7ffbef7b:
            return "WBEM_E_PROVIDER_NOT_REGISTERED";  // WBEM_E_PROVIDER_NOT_REGISTERED
          case -0x7ffbef7a:
            return "WBEM_E_FATAL_TRANSPORT_ERROR";  // WBEM_E_FATAL_TRANSPORT_ERROR
          case -0x7ffbef79:
            return "WBEM_E_ENCRYPTED_CONNECTION_REQUIRED";  // WBEM_E_ENCRYPTED_CONNECTION_REQUIRED
          case -0x7ffbef78:
            return "WBEM_E_PROVIDER_TIMED_OUT";  // WBEM_E_PROVIDER_TIMED_OUT
          case -0x7ffbef77:
            return "WBEM_E_NO_KEY";  // WBEM_E_NO_KEY
          case -0x7ffbef76:
            return "WBEM_E_PROVIDER_DISABLED";  // WBEM_E_PROVIDER_DISABLED
          }
        }
        else if (error_code < -0x7ffbdffe) {
          if (error_code == -0x7ffbdfff) {
            return "WBEMESS_E_REGISTRATION_TOO_BROAD";  // WBEMESS_E_REGISTRATION_TOO_BROAD
          }
          switch(error_code) {
          case -0x7ffbecf6:
            return "SCHED_E_TASK_NOT_READY";  // SCHED_E_TASK_NOT_READY
          case -0x7ffbecf5:
            return "SCHED_E_TASK_NOT_RUNNING";  // SCHED_E_TASK_NOT_RUNNING
          case -0x7ffbecf4:
            return "SCHED_E_SERVICE_NOT_INSTALLED";  // SCHED_E_SERVICE_NOT_INSTALLED
          case -0x7ffbecf3:
            return "SCHED_E_CANNOT_OPEN_TASK";  // SCHED_E_CANNOT_OPEN_TASK
          case -0x7ffbecf2:
            return "SCHED_E_INVALID_TASK";  // SCHED_E_INVALID_TASK
          case -0x7ffbecf1:
            return "SCHED_E_ACCOUNT_INFORMATION_NOT_SET";  // SCHED_E_ACCOUNT_INFORMATION_NOT_SET
          case -0x7ffbecf0:
            return "SCHED_E_ACCOUNT_NAME_NOT_FOUND";  // SCHED_E_ACCOUNT_NAME_NOT_FOUND
          case -0x7ffbecef:
            return "SCHED_E_ACCOUNT_DBASE_CORRUPT";  // SCHED_E_ACCOUNT_DBASE_CORRUPT
          case -0x7ffbecee:
            return "SCHED_E_NO_SECURITY_SERVICES";  // SCHED_E_NO_SECURITY_SERVICES
          case -0x7ffbeced:
            return "SCHED_E_UNKNOWN_OBJECT_VERSION";  // SCHED_E_UNKNOWN_OBJECT_VERSION
          case -0x7ffbecec:
            return "SCHED_E_UNSUPPORTED_ACCOUNT_OPTION";  // SCHED_E_UNSUPPORTED_ACCOUNT_OPTION
          case -0x7ffbeceb:
            return "SCHED_E_SERVICE_NOT_RUNNING";  // SCHED_E_SERVICE_NOT_RUNNING
          }
        }
        else if (error_code < -0x7ffbbfde) {
          if (error_code == -0x7ffbbfdf) {
            return "WBEMMOF_E_DUPLICATE_QUALIFIER";  // WBEMMOF_E_DUPLICATE_QUALIFIER
          }
          if (error_code < -0x7ffbbfef) {
            if (error_code == -0x7ffbbff0) {
              return "WBEMMOF_E_INVALID_AMENDMENT_SYNTAX";  // WBEMMOF_E_INVALID_AMENDMENT_SYNTAX
            }
            if (error_code < -0x7ffbbff7) {
              if (error_code == -0x7ffbbff8) {
                return "WBEMMOF_E_EXPECTED_TYPE_IDENTIFIER";  // WBEMMOF_E_EXPECTED_TYPE_IDENTIFIER
              }
              if (error_code == -0x7ffbdffe) {
                return "WBEMESS_E_REGISTRATION_TOO_PRECISE";  // WBEMESS_E_REGISTRATION_TOO_PRECISE
              }
              if (error_code == -0x7ffbbfff) {
                return "WBEMMOF_E_EXPECTED_QUALIFIER_NAME";  // WBEMMOF_E_EXPECTED_QUALIFIER_NAME
              }
              if (error_code == -0x7ffbbffe) {
                return "WBEMMOF_E_EXPECTED_SEMI";  // WBEMMOF_E_EXPECTED_SEMI
              }
              if (error_code == -0x7ffbbffd) {
                return "WBEMMOF_E_EXPECTED_OPEN_BRACE";  // WBEMMOF_E_EXPECTED_OPEN_BRACE
              }
              if (error_code == -0x7ffbbffc) {
                return "WBEMMOF_E_EXPECTED_CLOSE_BRACE";  // WBEMMOF_E_EXPECTED_CLOSE_BRACE
              }
              if (error_code == -0x7ffbbffb) {
                return "WBEMMOF_E_EXPECTED_CLOSE_BRACKET";  // WBEMMOF_E_EXPECTED_CLOSE_BRACKET
              }
              if (error_code == -0x7ffbbffa) {
                return "WBEMMOF_E_EXPECTED_CLOSE_PAREN";  // WBEMMOF_E_EXPECTED_CLOSE_PAREN
              }
              if (error_code == -0x7ffbbff9) {
                return "WBEMMOF_E_ILLEGAL_CONSTANT_VALUE";  // WBEMMOF_E_ILLEGAL_CONSTANT_VALUE
              }
            }
            else {
              if (error_code == -0x7ffbbff7) {
                return "WBEMMOF_E_EXPECTED_OPEN_PAREN";  // WBEMMOF_E_EXPECTED_OPEN_PAREN
              }
              if (error_code == -0x7ffbbff6) {
                return "WBEMMOF_E_UNRECOGNIZED_TOKEN";  // WBEMMOF_E_UNRECOGNIZED_TOKEN
              }
              if (error_code == -0x7ffbbff5) {
                return "WBEMMOF_E_UNRECOGNIZED_TYPE";  // WBEMMOF_E_UNRECOGNIZED_TYPE
              }
              if (error_code == -0x7ffbbff4) {
                return "WBEMMOF_E_EXPECTED_PROPERTY_NAME";  // WBEMMOF_E_EXPECTED_PROPERTY_NAME
              }
              if (error_code == -0x7ffbbff3) {
                return "WBEMMOF_E_TYPEDEF_NOT_SUPPORTED";  // WBEMMOF_E_TYPEDEF_NOT_SUPPORTED
              }
              if (error_code == -0x7ffbbff2) {
                return "WBEMMOF_E_UNEXPECTED_ALIAS";  // WBEMMOF_E_UNEXPECTED_ALIAS
              }
              if (error_code == -0x7ffbbff1) {
                return "WBEMMOF_E_UNEXPECTED_ARRAY_INIT";  // WBEMMOF_E_UNEXPECTED_ARRAY_INIT
              }
            }
          }
          else {
            switch(error_code) {
            case -0x7ffbbfef:
              return "WBEMMOF_E_INVALID_DUPLICATE_AMENDMENT";  // WBEMMOF_E_INVALID_DUPLICATE_AMENDMENT
            case -0x7ffbbfee:
              return "WBEMMOF_E_INVALID_PRAGMA";  // WBEMMOF_E_INVALID_PRAGMA
            case -0x7ffbbfed:
              return "WBEMMOF_E_INVALID_NAMESPACE_SYNTAX";  // WBEMMOF_E_INVALID_NAMESPACE_SYNTAX
            case -0x7ffbbfec:
              return "WBEMMOF_E_EXPECTED_CLASS_NAME";  // WBEMMOF_E_EXPECTED_CLASS_NAME
            case -0x7ffbbfeb:
              return "WBEMMOF_E_TYPE_MISMATCH";  // WBEMMOF_E_TYPE_MISMATCH
            case -0x7ffbbfea:
              return "WBEMMOF_E_EXPECTED_ALIAS_NAME";  // WBEMMOF_E_EXPECTED_ALIAS_NAME
            case -0x7ffbbfe9:
              return "WBEMMOF_E_INVALID_CLASS_DECLARATION";  // WBEMMOF_E_INVALID_CLASS_DECLARATION
            case -0x7ffbbfe8:
              return "WBEMMOF_E_INVALID_INSTANCE_DECLARATION";  // WBEMMOF_E_INVALID_INSTANCE_DECLARATION
            case -0x7ffbbfe7:
              return "WBEMMOF_E_EXPECTED_DOLLAR";  // WBEMMOF_E_EXPECTED_DOLLAR
            case -0x7ffbbfe6:
              return "WBEMMOF_E_CIMTYPE_QUALIFIER";  // WBEMMOF_E_CIMTYPE_QUALIFIER
            case -0x7ffbbfe5:
              return "WBEMMOF_E_DUPLICATE_PROPERTY";  // WBEMMOF_E_DUPLICATE_PROPERTY
            case -0x7ffbbfe4:
              return "WBEMMOF_E_INVALID_NAMESPACE_SPECIFICATION";  // WBEMMOF_E_INVALID_NAMESPACE_SPECIFICATION
            case -0x7ffbbfe3:
              return "WBEMMOF_E_OUT_OF_RANGE";  // WBEMMOF_E_OUT_OF_RANGE
            case -0x7ffbbfe2:
              return "WBEMMOF_E_INVALID_FILE";  // WBEMMOF_E_INVALID_FILE
            case -0x7ffbbfe1:
              return "WBEMMOF_E_ALIASES_IN_EMBEDDED";  // WBEMMOF_E_ALIASES_IN_EMBEDDED
            case -0x7ffbbfe0:
              return "WBEMMOF_E_NULL_ARRAY_ELEM";  // WBEMMOF_E_NULL_ARRAY_ELEM
            }
          }
        }
        else if (error_code < -0x7ffb2fff) {
          if (error_code == -0x7ffb3000) {
            return "XACT_E_FIRST";  // XACT_E_FIRST
          }
          switch(error_code) {
          case -0x7ffbbfde:
            return "WBEMMOF_E_EXPECTED_FLAVOR_TYPE";  // WBEMMOF_E_EXPECTED_FLAVOR_TYPE
          case -0x7ffbbfdd:
            return "WBEMMOF_E_INCOMPATIBLE_FLAVOR_TYPES";  // WBEMMOF_E_INCOMPATIBLE_FLAVOR_TYPES
          case -0x7ffbbfdc:
            return "WBEMMOF_E_MULTIPLE_ALIASES";  // WBEMMOF_E_MULTIPLE_ALIASES
          case -0x7ffbbfdb:
            return "WBEMMOF_E_INCOMPATIBLE_FLAVOR_TYPES2";  // WBEMMOF_E_INCOMPATIBLE_FLAVOR_TYPES2
          case -0x7ffbbfda:
            return "WBEMMOF_E_NO_ARRAYS_RETURNED";  // WBEMMOF_E_NO_ARRAYS_RETURNED
          case -0x7ffbbfd9:
            return "WBEMMOF_E_MUST_BE_IN_OR_OUT";  // WBEMMOF_E_MUST_BE_IN_OR_OUT
          case -0x7ffbbfd8:
            return "WBEMMOF_E_INVALID_FLAGS_SYNTAX";  // WBEMMOF_E_INVALID_FLAGS_SYNTAX
          case -0x7ffbbfd7:
            return "WBEMMOF_E_EXPECTED_BRACE_OR_BAD_TYPE";  // WBEMMOF_E_EXPECTED_BRACE_OR_BAD_TYPE
          case -0x7ffbbfd6:
            return "WBEMMOF_E_UNSUPPORTED_CIMV22_QUAL_VALUE";  // WBEMMOF_E_UNSUPPORTED_CIMV22_QUAL_VALUE
          case -0x7ffbbfd5:
            return "WBEMMOF_E_UNSUPPORTED_CIMV22_DATA_TYPE";  // WBEMMOF_E_UNSUPPORTED_CIMV22_DATA_TYPE
          case -0x7ffbbfd4:
            return "WBEMMOF_E_INVALID_DELETEINSTANCE_SYNTAX";  // WBEMMOF_E_INVALID_DELETEINSTANCE_SYNTAX
          case -0x7ffbbfd3:
            return "WBEMMOF_E_INVALID_QUALIFIER_SYNTAX";  // WBEMMOF_E_INVALID_QUALIFIER_SYNTAX
          case -0x7ffbbfd2:
            return "WBEMMOF_E_QUALIFIER_USED_OUTSIDE_SCOPE";  // WBEMMOF_E_QUALIFIER_USED_OUTSIDE_SCOPE
          case -0x7ffbbfd1:
            return "WBEMMOF_E_ERROR_CREATING_TEMP_FILE";  // WBEMMOF_E_ERROR_CREATING_TEMP_FILE
          case -0x7ffbbfd0:
            return "WBEMMOF_E_ERROR_INVALID_INCLUDE_FILE";  // WBEMMOF_E_ERROR_INVALID_INCLUDE_FILE
          case -0x7ffbbfcf:
            return "WBEMMOF_E_INVALID_DELETECLASS_SYNTAX";  // WBEMMOF_E_INVALID_DELETECLASS_SYNTAX
          }
        }
        else {
          switch(error_code) {
          case -0x7ffb2fff:
            return "XACT_E_CANTRETAIN";  // XACT_E_CANTRETAIN
          case -0x7ffb2ffe:
            return "XACT_E_COMMITFAILED";  // XACT_E_COMMITFAILED
          case -0x7ffb2ffd:
            return "XACT_E_COMMITPREVENTED";  // XACT_E_COMMITPREVENTED
          case -0x7ffb2ffc:
            return "XACT_E_HEURISTICABORT";  // XACT_E_HEURISTICABORT
          case -0x7ffb2ffb:
            return "XACT_E_HEURISTICCOMMIT";  // XACT_E_HEURISTICCOMMIT
          case -0x7ffb2ffa:
            return "XACT_E_HEURISTICDAMAGE";  // XACT_E_HEURISTICDAMAGE
          case -0x7ffb2ff9:
            return "XACT_E_HEURISTICDANGER";  // XACT_E_HEURISTICDANGER
          case -0x7ffb2ff8:
            return "XACT_E_ISOLATIONLEVEL";  // XACT_E_ISOLATIONLEVEL
          case -0x7ffb2ff7:
            return "XACT_E_NOASYNC";  // XACT_E_NOASYNC
          case -0x7ffb2ff6:
            return "XACT_E_NOENLIST";  // XACT_E_NOENLIST
          case -0x7ffb2ff5:
            return "XACT_E_NOISORETAIN";  // XACT_E_NOISORETAIN
          case -0x7ffb2ff4:
            return "XACT_E_NORESOURCE";  // XACT_E_NORESOURCE
          case -0x7ffb2ff3:
            return "XACT_E_NOTCURRENT";  // XACT_E_NOTCURRENT
          case -0x7ffb2ff2:
            return "XACT_E_NOTRANSACTION";  // XACT_E_NOTRANSACTION
          case -0x7ffb2ff1:
            return "XACT_E_NOTSUPPORTED";  // XACT_E_NOTSUPPORTED
          }
        }
      }
      else if (error_code < -0x7ffb2f7f) {
        if (error_code == -0x7ffb2f80) {
          return "XACT_E_CLERKNOTFOUND";  // XACT_E_CLERKNOTFOUND
        }
        switch(error_code) {
        case -0x7ffb2fef:
          return "XACT_E_WRONGSTATE";  // XACT_E_WRONGSTATE
        case -0x7ffb2fee:
          return "XACT_E_WRONGUOW";  // XACT_E_WRONGUOW
        case -0x7ffb2fed:
          return "XACT_E_XTIONEXISTS";  // XACT_E_XTIONEXISTS
        case -0x7ffb2fec:
          return "XACT_E_NOIMPORTOBJECT";  // XACT_E_NOIMPORTOBJECT
        case -0x7ffb2feb:
          return "XACT_E_INVALIDCOOKIE";  // XACT_E_INVALIDCOOKIE
        case -0x7ffb2fea:
          return "XACT_E_INDOUBT";  // XACT_E_INDOUBT
        case -0x7ffb2fe9:
          return "XACT_E_NOTIMEOUT";  // XACT_E_NOTIMEOUT
        case -0x7ffb2fe8:
          return "XACT_E_ALREADYINPROGRESS";  // XACT_E_ALREADYINPROGRESS
        case -0x7ffb2fe7:
          return "XACT_E_ABORTED";  // XACT_E_ABORTED
        case -0x7ffb2fe6:
          return "XACT_E_LOGFULL";  // XACT_E_LOGFULL
        case -0x7ffb2fe5:
          return "XACT_E_TMNOTAVAILABLE";  // XACT_E_TMNOTAVAILABLE
        case -0x7ffb2fe4:
          return "XACT_E_CONNECTION_DOWN";  // XACT_E_CONNECTION_DOWN
        case -0x7ffb2fe3:
          return "XACT_E_CONNECTION_DENIED";  // XACT_E_CONNECTION_DENIED
        case -0x7ffb2fe2:
          return "XACT_E_REENLISTTIMEOUT";  // XACT_E_REENLISTTIMEOUT
        case -0x7ffb2fe1:
          return "XACT_E_TIP_CONNECT_FAILED";  // XACT_E_TIP_CONNECT_FAILED
        case -0x7ffb2fe0:
          return "XACT_E_TIP_PROTOCOL_ERROR";  // XACT_E_TIP_PROTOCOL_ERROR
        case -0x7ffb2fdf:
          return "XACT_E_TIP_PULL_FAILED";  // XACT_E_TIP_PULL_FAILED
        case -0x7ffb2fde:
          return "XACT_E_DEST_TMNOTAVAILABLE";  // XACT_E_DEST_TMNOTAVAILABLE
        case -0x7ffb2fdd:
          return "XACT_E_TIP_DISABLED";  // XACT_E_TIP_DISABLED
        case -0x7ffb2fdc:
          return "XACT_E_NETWORK_TX_DISABLED";  // XACT_E_NETWORK_TX_DISABLED
        case -0x7ffb2fdb:
          return "XACT_E_PARTNER_NETWORK_TX_DISABLED";  // XACT_E_PARTNER_NETWORK_TX_DISABLED
        case -0x7ffb2fda:
          return "XACT_E_XA_TX_DISABLED";  // XACT_E_XA_TX_DISABLED
        case -0x7ffb2fd9:
          return "XACT_E_UNABLE_TO_READ_DTC_CONFIG";  // XACT_E_UNABLE_TO_READ_DTC_CONFIG
        case -0x7ffb2fd8:
          return "XACT_E_UNABLE_TO_LOAD_DTC_PROXY";  // XACT_E_UNABLE_TO_LOAD_DTC_PROXY
        case -0x7ffb2fd7:
          return "XACT_E_LAST";  // XACT_E_LAST
        }
      }
      else if (error_code < -0x7ff8fb75) {
        if (error_code == -0x7ff8fb76) {
switchD_140008934_caseD_48a:
          return "ERROR_ILLEGAL_ELEMENT_ADDRESS";  // ERROR_ILLEGAL_ELEMENT_ADDRESS
        }
        if (error_code < -0x7ff8ff48) {
          if (error_code == -0x7ff8ff49) {
LAB_1400084f3:
            return "ERROR_ALREADY_EXISTS";  // ERROR_ALREADY_EXISTS
          }
          if (error_code < -0x7ff8ffbc) {
            if (error_code == -0x7ff8ffbd) {
LAB_14000804d:
              return "ERROR_BAD_NET_NAME";  // ERROR_BAD_NET_NAME
            }
            if (error_code < -0x7ff8fff1) {
              if (error_code == -0x7ff8fff2) {
                return "E_OUTOFMEMORY";  // E_OUTOFMEMORY
              }
              if (error_code < -0x7ffb1fd7) {
                if (error_code == -0x7ffb1fd8) {
                  return "CO_E_THREADINGMODEL_CHANGED";  // CO_E_THREADINGMODEL_CHANGED
                }
                if (error_code < -0x7ffb1ff8) {
                  if (error_code == -0x7ffb1ff9) {
                    return "CONTEXT_E_OLDREF";  // CONTEXT_E_OLDREF
                  }
                  if (error_code < -0x7ffb1fff) {
                    if (error_code == -0x7ffb2000) {
                      return "CONTEXT_E_FIRST";  // CONTEXT_E_FIRST
                    }
                    if (error_code == -0x7ffb2f7f) {
                      return "XACT_E_CLERKEXISTS";  // XACT_E_CLERKEXISTS
                    }
                    if (error_code == -0x7ffb2f7e) {
                      return "XACT_E_RECOVERYINPROGRESS";  // XACT_E_RECOVERYINPROGRESS
                    }
                    if (error_code == -0x7ffb2f7d) {
                      return "XACT_E_TRANSACTIONCLOSED";  // XACT_E_TRANSACTIONCLOSED
                    }
                    if (error_code == -0x7ffb2f7c) {
                      return "XACT_E_INVALIDLSN";  // XACT_E_INVALIDLSN
                    }
                    if (error_code == -0x7ffb2f7b) {
                      return "XACT_E_REPLAYREQUEST";  // XACT_E_REPLAYREQUEST
                    }
                  }
                  else {
                    if (error_code == -0x7ffb1ffe) {
                      return "CONTEXT_E_ABORTED";  // CONTEXT_E_ABORTED
                    }
                    if (error_code == -0x7ffb1ffd) {
                      return "CONTEXT_E_ABORTING";  // CONTEXT_E_ABORTING
                    }
                    if (error_code == -0x7ffb1ffc) {
                      return "CONTEXT_E_NOCONTEXT";  // CONTEXT_E_NOCONTEXT
                    }
                    if (error_code == -0x7ffb1ffa) {
                      return "CONTEXT_E_SYNCH_TIMEOUT";  // CONTEXT_E_SYNCH_TIMEOUT
                    }
                  }
                }
                else {
                  if (error_code == -0x7ffb1ff4) {
                    return "CONTEXT_E_ROLENOTFOUND";  // CONTEXT_E_ROLENOTFOUND
                  }
                  if (error_code == -0x7ffb1ff1) {
                    return "CONTEXT_E_TMNOTAVAILABLE";  // CONTEXT_E_TMNOTAVAILABLE
                  }
                  if (error_code == -0x7ffb1fdf) {
                    return "CO_E_ACTIVATIONFAILED";  // CO_E_ACTIVATIONFAILED
                  }
                  if (error_code == -0x7ffb1fde) {
                    return "CO_E_ACTIVATIONFAILED_EVENTLOGGED";  // CO_E_ACTIVATIONFAILED_EVENTLOGGED
                  }
                  if (error_code == -0x7ffb1fdd) {
                    return "CO_E_ACTIVATIONFAILED_CATALOGERROR";  // CO_E_ACTIVATIONFAILED_CATALOGERROR
                  }
                  if (error_code == -0x7ffb1fdc) {
                    return "CO_E_ACTIVATIONFAILED_TIMEOUT";  // CO_E_ACTIVATIONFAILED_TIMEOUT
                  }
                  if (error_code == -0x7ffb1fdb) {
                    return "CO_E_INITIALIZATIONFAILED";  // CO_E_INITIALIZATIONFAILED
                  }
                  if (error_code == -0x7ffb1fda) {
                    return "CONTEXT_E_NOJIT";  // CONTEXT_E_NOJIT
                  }
                  if (error_code == -0x7ffb1fd9) {
                    return "CONTEXT_E_NOTRANSACTION";  // CONTEXT_E_NOTRANSACTION
                  }
                }
              }
              else if (error_code < -0x7ff8fffb) {
                if (error_code == -0x7ff8fffc) {
LAB_140007d30:
                  return "ERROR_TOO_MANY_OPEN_FILES";  // ERROR_TOO_MANY_OPEN_FILES
                }
                if (error_code < -0x7ffb1fd1) {
                  if (error_code == -0x7ffb1fd2) {
                    return "CO_E_NOSYNCHRONIZATION";  // CO_E_NOSYNCHRONIZATION
                  }
                  if (error_code == -0x7ffb1fd7) {
                    return "CO_E_NOIISINTRINSICS";  // CO_E_NOIISINTRINSICS
                  }
                  if (error_code == -0x7ffb1fd6) {
                    return "CO_E_NOCOOKIES";  // CO_E_NOCOOKIES
                  }
                  if (error_code == -0x7ffb1fd5) {
                    return "CO_E_DBERROR";  // CO_E_DBERROR
                  }
                  if (error_code == -0x7ffb1fd4) {
                    return "CO_E_NOTPOOLED";  // CO_E_NOTPOOLED
                  }
                  if (error_code == -0x7ffb1fd3) {
                    return "CO_E_NOTCONSTRUCTED";  // CO_E_NOTCONSTRUCTED
                  }
                }
                else {
                  if (error_code == -0x7ffb1fd1) {
                    return "CONTEXT_E_LAST";  // CONTEXT_E_LAST
                  }
                  if (error_code == -0x7ff8ffff) {
                    return "ERROR_INVALID_FUNCTION";  // ERROR_INVALID_FUNCTION
                  }
                  if (error_code == -0x7ff8fffe) goto LAB_140007d38;
                  if (error_code == -0x7ff8fffd) goto LAB_1400031db;
                }
              }
              else {
                if (error_code == -0x7ff8fffb) {
                  return "E_ACCESSDENIED";  // E_ACCESSDENIED
                }
                if (error_code == -0x7ff8fffa) {
                  return "E_HANDLE";  // E_HANDLE
                }
                if (error_code == -0x7ff8fff9) {
LAB_140007daa:
                  return "ERROR_ARENA_TRASHED";  // ERROR_ARENA_TRASHED
                }
                if (error_code == -0x7ff8fff8) {
LAB_140007da2:
                  return "ERROR_NOT_ENOUGH_MEMORY";  // ERROR_NOT_ENOUGH_MEMORY
                }
                if (error_code == -0x7ff8fff7) {
LAB_140007d9a:
                  return "ERROR_INVALID_BLOCK";  // ERROR_INVALID_BLOCK
                }
                if (error_code == -0x7ff8fff6) {
LAB_140007d92:
                  return "ERROR_BAD_ENVIRONMENT";  // ERROR_BAD_ENVIRONMENT
                }
                if (error_code == -0x7ff8fff5) goto LAB_140007dba;
                if (error_code == -0x7ff8fff4) goto LAB_140007dee;
                if (error_code == -0x7ff8fff3) goto LAB_140003257;
              }
            }
            else {
              switch(error_code) {
              case -0x7ff8fff1:
switchD_14000329a_caseD_8007000f:
                return "ERROR_INVALID_DRIVE";  // ERROR_INVALID_DRIVE
              case -0x7ff8fff0:
switchD_14000329a_caseD_80070010:
                return "ERROR_CURRENT_DIRECTORY";  // ERROR_CURRENT_DIRECTORY
              case -0x7ff8ffef:
switchD_14000329a_caseD_80070011:
                return "ERROR_NOT_SAME_DEVICE";  // ERROR_NOT_SAME_DEVICE
              case -0x7ff8ffee:
switchD_14000329a_caseD_80070012:
                return "ERROR_NO_MORE_FILES";  // ERROR_NO_MORE_FILES
              case -0x7ff8ffed:
switchD_14000329a_caseD_80070013:
                return "ERROR_WRITE_PROTECT";  // ERROR_WRITE_PROTECT
              case -0x7ff8ffec:
switchD_14000329a_caseD_80070014:
                return "ERROR_BAD_UNIT";  // ERROR_BAD_UNIT
              case -0x7ff8ffeb:
switchD_14000329a_caseD_80070015:
                return "ERROR_NOT_READY & DIERR_NOTINITIALIZED";  // ERROR_NOT_READY & DIERR_NOTINITIALIZED
              case -0x7ff8ffea:
switchD_14000329a_caseD_80070016:
                return "ERROR_BAD_COMMAND";  // ERROR_BAD_COMMAND
              case -0x7ff8ffe9:
switchD_14000329a_caseD_80070017:
                return "ERROR_CRC";  // ERROR_CRC
              case -0x7ff8ffe8:
switchD_14000329a_caseD_80070018:
                return "ERROR_BAD_LENGTH";  // ERROR_BAD_LENGTH
              case -0x7ff8ffe7:
switchD_14000329a_caseD_80070019:
                return "ERROR_SEEK";  // ERROR_SEEK
              case -0x7ff8ffe6:
switchD_14000329a_caseD_8007001a:
                return "ERROR_NOT_DOS_DISK";  // ERROR_NOT_DOS_DISK
              case -0x7ff8ffe5:
switchD_14000329a_caseD_8007001b:
                return "ERROR_SECTOR_NOT_FOUND";  // ERROR_SECTOR_NOT_FOUND
              case -0x7ff8ffe4:
switchD_14000329a_caseD_8007001c:
                return "ERROR_OUT_OF_PAPER";  // ERROR_OUT_OF_PAPER
              case -0x7ff8ffe3:
switchD_14000329a_caseD_8007001d:
                return "ERROR_WRITE_FAULT";  // ERROR_WRITE_FAULT
              case -0x7ff8ffe2:
switchD_14000329a_caseD_8007001e:
                return "ERROR_READ_FAULT & DIERR_INPUTLOST";  // ERROR_READ_FAULT & DIERR_INPUTLOST
              case -0x7ff8ffe1:
switchD_14000329a_caseD_8007001f:
                return "ERROR_GEN_FAILURE";  // ERROR_GEN_FAILURE
              case -0x7ff8ffe0:
switchD_14000329a_caseD_80070020:
                return "ERROR_SHARING_VIOLATION";  // ERROR_SHARING_VIOLATION
              case -0x7ff8ffdf:
switchD_14000329a_caseD_80070021:
                return "ERROR_LOCK_VIOLATION";  // ERROR_LOCK_VIOLATION
              case -0x7ff8ffde:
switchD_14000329a_caseD_80070022:
                return "ERROR_WRONG_DISK";  // ERROR_WRONG_DISK
              case -0x7ff8ffdc:
switchD_14000329a_caseD_80070024:
                return "ERROR_SHARING_BUFFER_EXCEEDED";  // ERROR_SHARING_BUFFER_EXCEEDED
              case -0x7ff8ffda:
switchD_14000329a_caseD_80070026:
                return "ERROR_HANDLE_EOF";  // ERROR_HANDLE_EOF
              case -0x7ff8ffd9:
switchD_14000329a_caseD_80070027:
                return "ERROR_HANDLE_DISK_FULL";  // ERROR_HANDLE_DISK_FULL
              case -0x7ff8ffce:
switchD_14000329a_caseD_80070032:
                return "ERROR_NOT_SUPPORTED";  // ERROR_NOT_SUPPORTED
              case -0x7ff8ffcd:
switchD_14000329a_caseD_80070033:
                return "ERROR_REM_NOT_LIST";  // ERROR_REM_NOT_LIST
              case -0x7ff8ffcc:
switchD_14000329a_caseD_80070034:
                return "ERROR_DUP_NAME";  // ERROR_DUP_NAME
              case -0x7ff8ffcb:
switchD_14000329a_caseD_80070035:
                return "ERROR_BAD_NETPATH";  // ERROR_BAD_NETPATH
              case -0x7ff8ffca:
switchD_14000329a_caseD_80070036:
                return "ERROR_NETWORK_BUSY";  // ERROR_NETWORK_BUSY
              case -0x7ff8ffc9:
switchD_14000329a_caseD_80070037:
                return "ERROR_DEV_NOT_EXIST";  // ERROR_DEV_NOT_EXIST
              case -0x7ff8ffc8:
switchD_14000329a_caseD_80070038:
                return "ERROR_TOO_MANY_CMDS";  // ERROR_TOO_MANY_CMDS
              case -0x7ff8ffc7:
switchD_14000329a_caseD_80070039:
                return "ERROR_ADAP_HDW_ERR";  // ERROR_ADAP_HDW_ERR
              case -0x7ff8ffc6:
switchD_14000329a_caseD_8007003a:
                return "ERROR_BAD_NET_RESP";  // ERROR_BAD_NET_RESP
              case -0x7ff8ffc5:
                goto switchD_14000329a_caseD_8007003b;
              case -0x7ff8ffc4:
switchD_14000329a_caseD_8007003c:
                return "ERROR_BAD_REM_ADAP";  // ERROR_BAD_REM_ADAP
              case -0x7ff8ffc3:
switchD_14000329a_caseD_8007003d:
                return "ERROR_PRINTQ_FULL";  // ERROR_PRINTQ_FULL
              case -0x7ff8ffc2:
switchD_14000329a_caseD_8007003e:
                return "ERROR_NO_SPOOL_SPACE";  // ERROR_NO_SPOOL_SPACE
              case -0x7ff8ffc1:
switchD_14000329a_caseD_8007003f:
                return "ERROR_PRINT_CANCELLED";  // ERROR_PRINT_CANCELLED
              case -0x7ff8ffc0:
switchD_14000329a_caseD_80070040:
                return "ERROR_NETNAME_DELETED";  // ERROR_NETNAME_DELETED
              case -0x7ff8ffbf:
switchD_14000329a_caseD_80070041:
                return "ERROR_NETWORK_ACCESS_DENIED";  // ERROR_NETWORK_ACCESS_DENIED
              case -0x7ff8ffbe:
switchD_14000329a_caseD_80070042:
                return "ERROR_BAD_DEV_TYPE";  // ERROR_BAD_DEV_TYPE
              }
            }
          }
          else {
            switch(error_code) {
            case -0x7ff8ffbc:
switchD_1400032c7_caseD_80070044:
              return "ERROR_TOO_MANY_NAMES";  // ERROR_TOO_MANY_NAMES
            case -0x7ff8ffbb:
switchD_1400032c7_caseD_80070045:
              return "ERROR_TOO_MANY_SESS";  // ERROR_TOO_MANY_SESS
            case -0x7ff8ffba:
switchD_1400032c7_caseD_80070046:
              return "ERROR_SHARING_PAUSED";  // ERROR_SHARING_PAUSED
            case -0x7ff8ffb9:
switchD_1400032c7_caseD_80070047:
              return "ERROR_REQ_NOT_ACCEP";  // ERROR_REQ_NOT_ACCEP
            case -0x7ff8ffb8:
switchD_1400032c7_caseD_80070048:
              return "ERROR_REDIR_PAUSED";  // ERROR_REDIR_PAUSED
            case -0x7ff8ffb0:
switchD_1400032c7_caseD_80070050:
              return "ERROR_FILE_EXISTS";  // ERROR_FILE_EXISTS
            case -0x7ff8ffae:
switchD_1400032c7_caseD_80070052:
              return "ERROR_CANNOT_MAKE";  // ERROR_CANNOT_MAKE
            case -0x7ff8ffad:
switchD_1400032c7_caseD_80070053:
              return "ERROR_FAIL_I24";  // ERROR_FAIL_I24
            case -0x7ff8ffac:
switchD_1400032c7_caseD_80070054:
              return "ERROR_OUT_OF_STRUCTURES";  // ERROR_OUT_OF_STRUCTURES
            case -0x7ff8ffab:
switchD_1400032c7_caseD_80070055:
              return "ERROR_ALREADY_ASSIGNED";  // ERROR_ALREADY_ASSIGNED
            case -0x7ff8ffaa:
switchD_1400032c7_caseD_80070056:
              return "ERROR_INVALID_PASSWORD";  // ERROR_INVALID_PASSWORD
            case -0x7ff8ffa9:
              return "E_INVALIDARG";  // E_INVALIDARG
            case -0x7ff8ffa8:
switchD_1400032c7_caseD_80070058:
              return "ERROR_NET_WRITE_FAULT";  // ERROR_NET_WRITE_FAULT
            case -0x7ff8ffa7:
switchD_1400032c7_caseD_80070059:
              return "ERROR_NO_PROC_SLOTS";  // ERROR_NO_PROC_SLOTS
            case -0x7ff8ff9c:
switchD_1400032c7_caseD_80070064:
              return "ERROR_TOO_MANY_SEMAPHORES";  // ERROR_TOO_MANY_SEMAPHORES
            case -0x7ff8ff9b:
switchD_1400032c7_caseD_80070065:
              return "ERROR_EXCL_SEM_ALREADY_OWNED";  // ERROR_EXCL_SEM_ALREADY_OWNED
            case -0x7ff8ff9a:
switchD_1400032c7_caseD_80070066:
              return "ERROR_SEM_IS_SET";  // ERROR_SEM_IS_SET
            case -0x7ff8ff99:
switchD_1400032c7_caseD_80070067:
              return "ERROR_TOO_MANY_SEM_REQUESTS";  // ERROR_TOO_MANY_SEM_REQUESTS
            case -0x7ff8ff98:
switchD_1400032c7_caseD_80070068:
              return "ERROR_INVALID_AT_INTERRUPT_TIME";  // ERROR_INVALID_AT_INTERRUPT_TIME
            case -0x7ff8ff97:
switchD_1400032c7_caseD_80070069:
              return "ERROR_SEM_OWNER_DIED";  // ERROR_SEM_OWNER_DIED
            case -0x7ff8ff96:
switchD_1400032c7_caseD_8007006a:
              return "ERROR_SEM_USER_LIMIT";  // ERROR_SEM_USER_LIMIT
            case -0x7ff8ff95:
switchD_1400032c7_caseD_8007006b:
              return "ERROR_DISK_CHANGE";  // ERROR_DISK_CHANGE
            case -0x7ff8ff94:
switchD_1400032c7_caseD_8007006c:
              return "ERROR_DRIVE_LOCKED";  // ERROR_DRIVE_LOCKED
            case -0x7ff8ff93:
switchD_1400032c7_caseD_8007006d:
              return "ERROR_BROKEN_PIPE";  // ERROR_BROKEN_PIPE
            case -0x7ff8ff92:
switchD_1400032c7_caseD_8007006e:
              return "ERROR_OPEN_FAILED";  // ERROR_OPEN_FAILED
            case -0x7ff8ff91:
switchD_1400032c7_caseD_8007006f:
              return "ERROR_BUFFER_OVERFLOW";  // ERROR_BUFFER_OVERFLOW
            case -0x7ff8ff90:
switchD_1400032c7_caseD_80070070:
              return "ERROR_DISK_FULL";  // ERROR_DISK_FULL
            case -0x7ff8ff8f:
switchD_1400032c7_caseD_80070071:
              return "ERROR_NO_MORE_SEARCH_HANDLES";  // ERROR_NO_MORE_SEARCH_HANDLES
            case -0x7ff8ff8e:
switchD_1400032c7_caseD_80070072:
              return "ERROR_INVALID_TARGET_HANDLE";  // ERROR_INVALID_TARGET_HANDLE
            case -0x7ff8ff8b:
switchD_1400032c7_caseD_80070075:
              return "ERROR_INVALID_CATEGORY";  // ERROR_INVALID_CATEGORY
            case -0x7ff8ff8a:
switchD_1400032c7_caseD_80070076:
              return "ERROR_INVALID_VERIFY_SWITCH";  // ERROR_INVALID_VERIFY_SWITCH
            case -0x7ff8ff89:
switchD_1400032c7_caseD_80070077:
              return "ERROR_BAD_DRIVER_LEVEL & DIERR_BADDRIVERVER";  // ERROR_BAD_DRIVER_LEVEL & DIERR_BADDRIVERVER
            case -0x7ff8ff88:
switchD_1400032c7_caseD_80070078:
              return "ERROR_CALL_NOT_IMPLEMENTED";  // ERROR_CALL_NOT_IMPLEMENTED
            case -0x7ff8ff87:
switchD_1400032c7_caseD_80070079:
              return "ERROR_SEM_TIMEOUT";  // ERROR_SEM_TIMEOUT
            case -0x7ff8ff86:
switchD_1400032c7_caseD_8007007a:
              return "ERROR_INSUFFICIENT_BUFFER";  // ERROR_INSUFFICIENT_BUFFER
            case -0x7ff8ff85:
switchD_1400032c7_caseD_8007007b:
              return "ERROR_INVALID_NAME";  // ERROR_INVALID_NAME
            case -0x7ff8ff84:
switchD_1400032c7_caseD_8007007c:
              return "ERROR_INVALID_LEVEL";  // ERROR_INVALID_LEVEL
            case -0x7ff8ff83:
switchD_1400032c7_caseD_8007007d:
              return "ERROR_NO_VOLUME_LABEL";  // ERROR_NO_VOLUME_LABEL
            case -0x7ff8ff82:
switchD_1400032c7_caseD_8007007e:
              return "ERROR_MOD_NOT_FOUND";  // ERROR_MOD_NOT_FOUND
            case -0x7ff8ff81:
switchD_1400032c7_caseD_8007007f:
              return "ERROR_PROC_NOT_FOUND";  // ERROR_PROC_NOT_FOUND
            case -0x7ff8ff80:
switchD_1400032c7_caseD_80070080:
              return "ERROR_WAIT_NO_CHILDREN";  // ERROR_WAIT_NO_CHILDREN
            case -0x7ff8ff7f:
switchD_1400032c7_caseD_80070081:
              return "ERROR_CHILD_NOT_COMPLETE";  // ERROR_CHILD_NOT_COMPLETE
            case -0x7ff8ff7e:
switchD_1400032c7_caseD_80070082:
              return "ERROR_DIRECT_ACCESS_HANDLE";  // ERROR_DIRECT_ACCESS_HANDLE
            case -0x7ff8ff7d:
switchD_1400032c7_caseD_80070083:
              return "ERROR_NEGATIVE_SEEK";  // ERROR_NEGATIVE_SEEK
            case -0x7ff8ff7c:
switchD_1400032c7_caseD_80070084:
              return "ERROR_SEEK_ON_DEVICE";  // ERROR_SEEK_ON_DEVICE
            case -0x7ff8ff7b:
switchD_1400032c7_caseD_80070085:
              return "ERROR_IS_JOIN_TARGET";  // ERROR_IS_JOIN_TARGET
            case -0x7ff8ff7a:
switchD_1400032c7_caseD_80070086:
              return "ERROR_IS_JOINED";  // ERROR_IS_JOINED
            case -0x7ff8ff79:
switchD_1400032c7_caseD_80070087:
              return "ERROR_IS_SUBSTED";  // ERROR_IS_SUBSTED
            case -0x7ff8ff78:
switchD_1400032c7_caseD_80070088:
              return "ERROR_NOT_JOINED";  // ERROR_NOT_JOINED
            case -0x7ff8ff77:
switchD_1400032c7_caseD_80070089:
              return "ERROR_NOT_SUBSTED";  // ERROR_NOT_SUBSTED
            case -0x7ff8ff76:
switchD_1400032c7_caseD_8007008a:
              return "ERROR_JOIN_TO_JOIN";  // ERROR_JOIN_TO_JOIN
            case -0x7ff8ff75:
switchD_1400032c7_caseD_8007008b:
              return "ERROR_SUBST_TO_SUBST";  // ERROR_SUBST_TO_SUBST
            case -0x7ff8ff74:
switchD_1400032c7_caseD_8007008c:
              return "ERROR_JOIN_TO_SUBST";  // ERROR_JOIN_TO_SUBST
            case -0x7ff8ff73:
switchD_1400032c7_caseD_8007008d:
              return "ERROR_SUBST_TO_JOIN";  // ERROR_SUBST_TO_JOIN
            case -0x7ff8ff72:
switchD_1400032c7_caseD_8007008e:
              return "ERROR_BUSY_DRIVE";  // ERROR_BUSY_DRIVE
            case -0x7ff8ff71:
switchD_1400032c7_caseD_8007008f:
              return "ERROR_SAME_DRIVE";  // ERROR_SAME_DRIVE
            case -0x7ff8ff70:
switchD_1400032c7_caseD_80070090:
              return "ERROR_DIR_NOT_ROOT";  // ERROR_DIR_NOT_ROOT
            case -0x7ff8ff6f:
switchD_1400032c7_caseD_80070091:
              return "ERROR_DIR_NOT_EMPTY";  // ERROR_DIR_NOT_EMPTY
            case -0x7ff8ff6e:
switchD_1400032c7_caseD_80070092:
              return "ERROR_IS_SUBST_PATH";  // ERROR_IS_SUBST_PATH
            case -0x7ff8ff6d:
switchD_1400032c7_caseD_80070093:
              return "ERROR_IS_JOIN_PATH";  // ERROR_IS_JOIN_PATH
            case -0x7ff8ff6c:
switchD_1400032c7_caseD_80070094:
              return "ERROR_PATH_BUSY";  // ERROR_PATH_BUSY
            case -0x7ff8ff6b:
switchD_1400032c7_caseD_80070095:
              return "ERROR_IS_SUBST_TARGET";  // ERROR_IS_SUBST_TARGET
            case -0x7ff8ff6a:
switchD_1400032c7_caseD_80070096:
              return "ERROR_SYSTEM_TRACE";  // ERROR_SYSTEM_TRACE
            case -0x7ff8ff69:
switchD_1400032c7_caseD_80070097:
              return "ERROR_INVALID_EVENT_COUNT";  // ERROR_INVALID_EVENT_COUNT
            case -0x7ff8ff68:
switchD_1400032c7_caseD_80070098:
              return "ERROR_TOO_MANY_MUXWAITERS";  // ERROR_TOO_MANY_MUXWAITERS
            case -0x7ff8ff67:
switchD_1400032c7_caseD_80070099:
              return "ERROR_INVALID_LIST_FORMAT";  // ERROR_INVALID_LIST_FORMAT
            case -0x7ff8ff66:
switchD_1400032c7_caseD_8007009a:
              return "ERROR_LABEL_TOO_LONG";  // ERROR_LABEL_TOO_LONG
            case -0x7ff8ff65:
switchD_1400032c7_caseD_8007009b:
              return "ERROR_TOO_MANY_TCBS";  // ERROR_TOO_MANY_TCBS
            case -0x7ff8ff64:
switchD_1400032c7_caseD_8007009c:
              return "ERROR_SIGNAL_REFUSED";  // ERROR_SIGNAL_REFUSED
            case -0x7ff8ff63:
switchD_1400032c7_caseD_8007009d:
              return "ERROR_DISCARDED";  // ERROR_DISCARDED
            case -0x7ff8ff62:
switchD_1400032c7_caseD_8007009e:
              return "ERROR_NOT_LOCKED";  // ERROR_NOT_LOCKED
            case -0x7ff8ff61:
switchD_1400032c7_caseD_8007009f:
              return "ERROR_BAD_THREADID_ADDR";  // ERROR_BAD_THREADID_ADDR
            case -0x7ff8ff60:
switchD_1400032c7_caseD_800700a0:
              return "ERROR_BAD_ARGUMENTS";  // ERROR_BAD_ARGUMENTS
            case -0x7ff8ff5f:
switchD_1400032c7_caseD_800700a1:
              return "ERROR_BAD_PATHNAME";  // ERROR_BAD_PATHNAME
            case -0x7ff8ff5e:
switchD_1400032c7_caseD_800700a2:
              return "ERROR_SIGNAL_PENDING";  // ERROR_SIGNAL_PENDING
            case -0x7ff8ff5c:
switchD_1400032c7_caseD_800700a4:
              return "ERROR_MAX_THRDS_REACHED";  // ERROR_MAX_THRDS_REACHED
            case -0x7ff8ff59:
switchD_1400032c7_caseD_800700a7:
              return "ERROR_LOCK_FAILED";  // ERROR_LOCK_FAILED
            case -0x7ff8ff56:
switchD_1400032c7_caseD_800700aa:
              return "ERROR_BUSY & DIERR_ACQUIRED";  // ERROR_BUSY & DIERR_ACQUIRED
            case -0x7ff8ff53:
switchD_1400032c7_caseD_800700ad:
              return "ERROR_CANCEL_VIOLATION";  // ERROR_CANCEL_VIOLATION
            case -0x7ff8ff52:
switchD_1400032c7_caseD_800700ae:
              return "ERROR_ATOMIC_LOCKS_NOT_SUPPORTED";  // ERROR_ATOMIC_LOCKS_NOT_SUPPORTED
            case -0x7ff8ff4c:
switchD_1400032c7_caseD_800700b4:
              return "ERROR_INVALID_SEGMENT_NUMBER";  // ERROR_INVALID_SEGMENT_NUMBER
            case -0x7ff8ff4a:
switchD_1400032c7_caseD_800700b6:
              return "ERROR_INVALID_ORDINAL";  // ERROR_INVALID_ORDINAL
            }
          }
        }
        else if (error_code < -0x7ff8ff0f) {
          if (error_code == -0x7ff8ff10) {
LAB_1400086d7:
            return "ERROR_VC_DISCONNECTED";  // ERROR_VC_DISCONNECTED
          }
          switch(error_code) {
          case -0x7ff8ff46:
switchD_14000330b_caseD_800700ba:
            return "ERROR_INVALID_FLAG_NUMBER";  // ERROR_INVALID_FLAG_NUMBER
          case -0x7ff8ff45:
switchD_14000330b_caseD_800700bb:
            return "ERROR_SEM_NOT_FOUND";  // ERROR_SEM_NOT_FOUND
          case -0x7ff8ff44:
switchD_14000330b_caseD_800700bc:
            return "ERROR_INVALID_STARTING_CODESEG";  // ERROR_INVALID_STARTING_CODESEG
          case -0x7ff8ff43:
switchD_14000330b_caseD_800700bd:
            return "ERROR_INVALID_STACKSEG";  // ERROR_INVALID_STACKSEG
          case -0x7ff8ff42:
switchD_14000330b_caseD_800700be:
            return "ERROR_INVALID_MODULETYPE";  // ERROR_INVALID_MODULETYPE
          case -0x7ff8ff41:
switchD_14000330b_caseD_800700bf:
            return "ERROR_INVALID_EXE_SIGNATURE";  // ERROR_INVALID_EXE_SIGNATURE
          case -0x7ff8ff40:
switchD_14000330b_caseD_800700c0:
            return "ERROR_EXE_MARKED_INVALID";  // ERROR_EXE_MARKED_INVALID
          case -0x7ff8ff3f:
switchD_14000330b_caseD_800700c1:
            return "ERROR_BAD_EXE_FORMAT";  // ERROR_BAD_EXE_FORMAT
          case -0x7ff8ff3e:
switchD_14000330b_caseD_800700c2:
            return "ERROR_ITERATED_DATA_EXCEEDS_64k";  // ERROR_ITERATED_DATA_EXCEEDS_64k
          case -0x7ff8ff3d:
switchD_14000330b_caseD_800700c3:
            return "ERROR_INVALID_MINALLOCSIZE";  // ERROR_INVALID_MINALLOCSIZE
          case -0x7ff8ff3c:
switchD_14000330b_caseD_800700c4:
            return "ERROR_DYNLINK_FROM_INVALID_RING";  // ERROR_DYNLINK_FROM_INVALID_RING
          case -0x7ff8ff3b:
switchD_14000330b_caseD_800700c5:
            return "ERROR_IOPL_NOT_ENABLED";  // ERROR_IOPL_NOT_ENABLED
          case -0x7ff8ff3a:
switchD_14000330b_caseD_800700c6:
            return "ERROR_INVALID_SEGDPL";  // ERROR_INVALID_SEGDPL
          case -0x7ff8ff39:
switchD_14000330b_caseD_800700c7:
            return "ERROR_AUTODATASEG_EXCEEDS_64k";  // ERROR_AUTODATASEG_EXCEEDS_64k
          case -0x7ff8ff36:
switchD_14000330b_caseD_800700ca:
            return "ERROR_INFLOOP_IN_RELOC_CHAIN";  // ERROR_INFLOOP_IN_RELOC_CHAIN
          case -0x7ff8ff35:
switchD_14000330b_caseD_800700cb:
            return "ERROR_ENVVAR_NOT_FOUND";  // ERROR_ENVVAR_NOT_FOUND
          case -0x7ff8ff33:
switchD_14000330b_caseD_800700cd:
            return "ERROR_NO_SIGNAL_SENT";  // ERROR_NO_SIGNAL_SENT
          case -0x7ff8ff32:
switchD_14000330b_caseD_800700ce:
            return "ERROR_FILENAME_EXCED_RANGE";  // ERROR_FILENAME_EXCED_RANGE
          case -0x7ff8ff31:
switchD_14000330b_caseD_800700cf:
            return "ERROR_RING2_STACK_IN_USE";  // ERROR_RING2_STACK_IN_USE
          case -0x7ff8ff30:
switchD_14000330b_caseD_800700d0:
            return "ERROR_META_EXPANSION_TOO_LONG";  // ERROR_META_EXPANSION_TOO_LONG
          case -0x7ff8ff2f:
switchD_14000330b_caseD_800700d1:
            return "ERROR_INVALID_SIGNAL_NUMBER";  // ERROR_INVALID_SIGNAL_NUMBER
          case -0x7ff8ff2e:
switchD_14000330b_caseD_800700d2:
            return "ERROR_THREAD_1_INACTIVE";  // ERROR_THREAD_1_INACTIVE
          case -0x7ff8ff2c:
switchD_14000330b_caseD_800700d4:
            return "ERROR_LOCKED";  // ERROR_LOCKED
          case -0x7ff8ff2a:
switchD_14000330b_caseD_800700d6:
            return "ERROR_TOO_MANY_MODULES";  // ERROR_TOO_MANY_MODULES
          case -0x7ff8ff29:
switchD_14000330b_caseD_800700d7:
            return "ERROR_NESTING_NOT_ALLOWED";  // ERROR_NESTING_NOT_ALLOWED
          case -0x7ff8ff28:
switchD_14000330b_caseD_800700d8:
            return "ERROR_EXE_MACHINE_TYPE_MISMATCH";  // ERROR_EXE_MACHINE_TYPE_MISMATCH
          case -0x7ff8ff1a:
switchD_14000330b_caseD_800700e6:
            return "ERROR_BAD_PIPE";  // ERROR_BAD_PIPE
          case -0x7ff8ff19:
switchD_14000330b_caseD_800700e7:
            return "ERROR_PIPE_BUSY";  // ERROR_PIPE_BUSY
          case -0x7ff8ff18:
switchD_14000330b_caseD_800700e8:
            return "ERROR_NO_DATA";  // ERROR_NO_DATA
          case -0x7ff8ff17:
switchD_14000330b_caseD_800700e9:
            return "ERROR_PIPE_NOT_CONNECTED";  // ERROR_PIPE_NOT_CONNECTED
          case -0x7ff8ff16:
switchD_14000330b_caseD_800700ea:
            return "ERROR_MORE_DATA";  // ERROR_MORE_DATA
          }
        }
        else if (error_code < -0x7ff8fbd5) {
          if (error_code == -0x7ff8fbd6) goto switchD_140008934_caseD_42a;
          if (error_code < -0x7ff8fc12) {
            if (error_code == -0x7ff8fc13) goto switchD_14000886c_caseD_3ed;
            if (error_code < -0x7ff8fed1) {
              if (error_code == -0x7ff8fed2) {
LAB_1400087db:
                return "ERROR_DISK_TOO_FRAGMENTED";  // ERROR_DISK_TOO_FRAGMENTED
              }
              if (error_code < -0x7ff8feea) {
                if (error_code == -0x7ff8feeb) {
LAB_140008794:
                  return "ERROR_EA_TABLE_FULL";  // ERROR_EA_TABLE_FULL
                }
                if (error_code == -0x7ff8ff02) goto LAB_140008750;
                if (error_code == -0x7ff8ff01) goto LAB_140008748;
                if (error_code == -0x7ff8fefe) goto LAB_140008740;
                if (error_code == -0x7ff8fefd) goto LAB_140008738;
                if (error_code == -0x7ff8fef6) goto LAB_140008730;
                if (error_code == -0x7ff8fef5) goto LAB_140008758;
                if (error_code == -0x7ff8feed) goto LAB_14000879c;
                if (error_code == -0x7ff8feec) goto LAB_1400033b5;
              }
              else {
                if (error_code == -0x7ff8feea) {
LAB_14000878c:
                  return "ERROR_INVALID_EA_HANDLE";  // ERROR_INVALID_EA_HANDLE
                }
                if (error_code == -0x7ff8fee6) {
LAB_140008784:
                  return "ERROR_EAS_NOT_SUPPORTED";  // ERROR_EAS_NOT_SUPPORTED
                }
                if (error_code == -0x7ff8fee0) goto LAB_1400087a4;
                if (error_code == -0x7ff8fed6) goto LAB_1400087f3;
                if (error_code == -0x7ff8fed5) goto LAB_1400087eb;
                if (error_code == -0x7ff8fed4) goto LAB_1400087e3;
                if (error_code == -0x7ff8fed3) goto LAB_140003411;
              }
            }
            else if (error_code < -0x7ff8fc1b) {
              if (error_code == -0x7ff8fc1c) goto switchD_14000886c_caseD_3e4;
              if (error_code == -0x7ff8fed1) goto LAB_1400087fb;
              if (error_code == -0x7ff8fec3) goto LAB_140008839;
              if (error_code == -0x7ff8fe19) goto LAB_140008831;
              if (error_code == -0x7ff8fdea) goto LAB_140008829;
              if (error_code == -0x7ff8fde9) goto LAB_140008821;
              if (error_code == -0x7ff8fde8) goto LAB_140008841;
              if (error_code == -0x7ff8fc1e) goto switchD_14000886c_caseD_3e2;
              if (error_code == -0x7ff8fc1d) goto switchD_14000886c_caseD_3e3;
            }
            else {
              if (error_code == -0x7ff8fc1b) goto switchD_14000886c_caseD_3e5;
              if (error_code == -0x7ff8fc1a) goto switchD_14000886c_caseD_3e6;
              if (error_code == -0x7ff8fc19) goto switchD_14000886c_caseD_3e7;
              if (error_code == -0x7ff8fc17) goto switchD_14000886c_caseD_3e9;
              if (error_code == -0x7ff8fc16) goto switchD_14000886c_caseD_3ea;
              if (error_code == -0x7ff8fc15) goto switchD_14000886c_caseD_3eb;
              if (error_code == -0x7ff8fc14) goto switchD_14000886c_caseD_3ec;
            }
          }
          else {
            switch(error_code) {
            case -0x7ff8fc12:
              goto switchD_140003517_caseD_800703ee;
            case -0x7ff8fc11:
              goto switchD_140003517_caseD_800703ef;
            case -0x7ff8fc10:
              goto switchD_140003517_caseD_800703f0;
            case -0x7ff8fc0f:
              goto switchD_140003517_caseD_800703f1;
            case -0x7ff8fc0e:
              goto switchD_140003517_caseD_800703f2;
            case -0x7ff8fc0d:
              goto switchD_140003517_caseD_800703f3;
            case -0x7ff8fc0c:
              goto switchD_140003517_caseD_800703f4;
            case -0x7ff8fc0b:
              goto switchD_140003517_caseD_800703f5;
            case -0x7ff8fc0a:
              goto switchD_140003517_caseD_800703f6;
            case -0x7ff8fc09:
              goto switchD_140003517_caseD_800703f7;
            case -0x7ff8fc08:
              goto switchD_140003517_caseD_800703f8;
            case -0x7ff8fc07:
              goto switchD_140003517_caseD_800703f9;
            case -0x7ff8fc06:
              goto switchD_140003517_caseD_800703fa;
            case -0x7ff8fc05:
              goto switchD_140003517_caseD_800703fb;
            case -0x7ff8fc04:
              goto switchD_140003517_caseD_800703fc;
            case -0x7ff8fc03:
              goto switchD_140003517_caseD_800703fd;
            case -0x7ff8fc02:
              goto switchD_140003517_caseD_800703fe;
            case -0x7ff8fbe5:
              goto switchD_140003517_caseD_8007041b;
            case -0x7ff8fbe4:
              goto switchD_140003517_caseD_8007041c;
            case -0x7ff8fbe3:
              goto switchD_140003517_caseD_8007041d;
            case -0x7ff8fbe2:
              goto switchD_140003517_caseD_8007041e;
            case -0x7ff8fbe1:
              goto switchD_140003517_caseD_8007041f;
            case -0x7ff8fbe0:
              goto switchD_140003517_caseD_80070420;
            case -0x7ff8fbdf:
              goto switchD_140003517_caseD_80070421;
            case -0x7ff8fbde:
              goto switchD_140003517_caseD_80070422;
            case -0x7ff8fbdd:
              goto switchD_140003517_caseD_80070423;
            case -0x7ff8fbdc:
              goto switchD_140003517_caseD_80070424;
            case -0x7ff8fbdb:
              goto switchD_140003517_caseD_80070425;
            case -0x7ff8fbda:
              goto switchD_140003517_caseD_80070426;
            case -0x7ff8fbd9:
              goto switchD_140003517_caseD_80070427;
            case -0x7ff8fbd8:
              goto switchD_140003517_caseD_80070428;
            case -0x7ff8fbd7:
              goto switchD_140003517_caseD_80070429;
            }
          }
        }
        else {
          switch(error_code) {
          case -0x7ff8fbd5:
            goto switchD_140003544_caseD_8007042b;
          case -0x7ff8fbd4:
            goto switchD_140003544_caseD_8007042c;
          case -0x7ff8fbd3:
            goto switchD_140003544_caseD_8007042d;
          case -0x7ff8fbd2:
            goto switchD_140003544_caseD_8007042e;
          case -0x7ff8fbd1:
            goto switchD_140003544_caseD_8007042f;
          case -0x7ff8fbd0:
            goto switchD_140003544_caseD_80070430;
          case -0x7ff8fbcf:
            goto switchD_140003544_caseD_80070431;
          case -0x7ff8fbce:
            goto switchD_140003544_caseD_80070432;
          case -0x7ff8fbcd:
            goto switchD_140003544_caseD_80070433;
          case -0x7ff8fbcc:
            goto switchD_140003544_caseD_80070434;
          case -0x7ff8fbcb:
            goto switchD_140003544_caseD_80070435;
          case -0x7ff8fbca:
            goto switchD_140003544_caseD_80070436;
          case -0x7ff8fbc9:
            goto switchD_140003544_caseD_80070437;
          case -0x7ff8fbc8:
            goto switchD_140003544_caseD_80070438;
          case -0x7ff8fbc7:
            goto switchD_140003544_caseD_80070439;
          case -0x7ff8fbc6:
            goto switchD_140003544_caseD_8007043a;
          case -0x7ff8fbc5:
            goto switchD_140003544_caseD_8007043b;
          case -0x7ff8fbc4:
            goto switchD_140003544_caseD_8007043c;
          case -0x7ff8fbb4:
            goto switchD_140003544_caseD_8007044c;
          case -0x7ff8fbb3:
            goto switchD_140003544_caseD_8007044d;
          case -0x7ff8fbb2:
            goto switchD_140003544_caseD_8007044e;
          case -0x7ff8fbb1:
            goto switchD_140003544_caseD_8007044f;
          case -0x7ff8fbb0:
            goto switchD_140003544_caseD_80070450;
          case -0x7ff8fbaf:
            goto switchD_140003544_caseD_80070451;
          case -0x7ff8fbae:
            goto switchD_140003544_caseD_80070452;
          case -0x7ff8fbad:
            goto switchD_140003544_caseD_80070453;
          case -0x7ff8fbac:
            goto switchD_140003544_caseD_80070454;
          case -0x7ff8fbab:
            goto switchD_140003544_caseD_80070455;
          case -0x7ff8fbaa:
            goto switchD_140003544_caseD_80070456;
          case -0x7ff8fba9:
            goto switchD_140003544_caseD_80070457;
          case -0x7ff8fba8:
            goto switchD_140003544_caseD_80070458;
          case -0x7ff8fba7:
            goto switchD_140003544_caseD_80070459;
          case -0x7ff8fba6:
            goto switchD_140003544_caseD_8007045a;
          case -0x7ff8fba5:
            goto switchD_140003544_caseD_8007045b;
          case -0x7ff8fba4:
            goto switchD_140003544_caseD_8007045c;
          case -0x7ff8fba3:
            goto switchD_140003544_caseD_8007045d;
          case -0x7ff8fba2:
            goto switchD_140003544_caseD_8007045e;
          case -0x7ff8fba1:
            goto switchD_140003544_caseD_8007045f;
          case -0x7ff8fba0:
            goto switchD_140003544_caseD_80070460;
          case -0x7ff8fb9f:
            goto switchD_140003544_caseD_80070461;
          case -0x7ff8fb9e:
            goto switchD_140003544_caseD_80070462;
          case -0x7ff8fb9d:
            goto switchD_140003544_caseD_80070463;
          case -0x7ff8fb9c:
            goto switchD_140003544_caseD_80070464;
          case -0x7ff8fb9b:
            goto switchD_140003544_caseD_80070465;
          case -0x7ff8fb9a:
            goto switchD_140003544_caseD_80070466;
          case -0x7ff8fb99:
            goto switchD_140003544_caseD_80070467;
          case -0x7ff8fb98:
            goto switchD_140003544_caseD_80070468;
          case -0x7ff8fb97:
            goto switchD_140003544_caseD_80070469;
          case -0x7ff8fb96:
            goto switchD_140003544_caseD_8007046a;
          case -0x7ff8fb95:
            goto switchD_140003544_caseD_8007046b;
          case -0x7ff8fb94:
            goto switchD_140003544_caseD_8007046c;
          case -0x7ff8fb8c:
            goto switchD_140003544_caseD_80070474;
          case -0x7ff8fb8b:
            goto switchD_140003544_caseD_80070475;
          case -0x7ff8fb8a:
            goto switchD_140003544_caseD_80070476;
          case -0x7ff8fb82:
            goto switchD_140003544_caseD_8007047e;
          case -0x7ff8fb81:
            goto switchD_140003544_caseD_8007047f;
          case -0x7ff8fb80:
            goto switchD_140003544_caseD_80070480;
          case -0x7ff8fb7f:
            goto switchD_140003544_caseD_80070481;
          case -0x7ff8fb7e:
            goto switchD_140003544_caseD_80070482;
          case -0x7ff8fb7d:
            goto switchD_140003544_caseD_80070483;
          case -0x7ff8fb7c:
            goto switchD_140003544_caseD_80070484;
          case -0x7ff8fb7b:
            goto switchD_140003544_caseD_80070485;
          case -0x7ff8fb7a:
            goto switchD_140003544_caseD_80070486;
          case -0x7ff8fb79:
            goto switchD_140003544_caseD_80070487;
          case -0x7ff8fb78:
            goto switchD_140003544_caseD_80070488;
          case -0x7ff8fb77:
            goto switchD_140003544_caseD_80070489;
          }
        }
      }
      else {
        switch(error_code) {
        case -0x7ff8fb75:
switchD_14000356c_caseD_8007048b:
          return "ERROR_MAGAZINE_NOT_PRESENT";  // ERROR_MAGAZINE_NOT_PRESENT
        case -0x7ff8fb74:
switchD_14000356c_caseD_8007048c:
          return "ERROR_DEVICE_REINITIALIZATION_NEEDED";  // ERROR_DEVICE_REINITIALIZATION_NEEDED
        case -0x7ff8fb73:
switchD_14000356c_caseD_8007048d:
          return "ERROR_DEVICE_REQUIRES_CLEANING";  // ERROR_DEVICE_REQUIRES_CLEANING
        case -0x7ff8fb72:
switchD_14000356c_caseD_8007048e:
          return "ERROR_DEVICE_DOOR_OPEN";  // ERROR_DEVICE_DOOR_OPEN
        case -0x7ff8fb71:
switchD_14000356c_caseD_8007048f:
          return "ERROR_DEVICE_NOT_CONNECTED";  // ERROR_DEVICE_NOT_CONNECTED
        case -0x7ff8fb70:
switchD_14000356c_caseD_80070490:
          return "ERROR_NOT_FOUND & E_PROP_ID_UNSUPPORTED";  // ERROR_NOT_FOUND & E_PROP_ID_UNSUPPORTED
        case -0x7ff8fb6f:
switchD_14000356c_caseD_80070491:
          return "ERROR_NO_MATCH";  // ERROR_NO_MATCH
        case -0x7ff8fb6e:
switchD_14000356c_caseD_80070492:
          return "ERROR_SET_NOT_FOUND & E_PROP_SET_UNSUPPORTED";  // ERROR_SET_NOT_FOUND & E_PROP_SET_UNSUPPORTED
        case -0x7ff8fb6d:
switchD_14000356c_caseD_80070493:
          return "ERROR_POINT_NOT_FOUND";  // ERROR_POINT_NOT_FOUND
        case -0x7ff8fb6c:
switchD_14000356c_caseD_80070494:
          return "ERROR_NO_TRACKING_SERVICE";  // ERROR_NO_TRACKING_SERVICE
        case -0x7ff8fb6b:
switchD_14000356c_caseD_80070495:
          return "ERROR_NO_VOLUME_ID";  // ERROR_NO_VOLUME_ID
        case -0x7ff8fb69:
switchD_14000356c_caseD_80070497:
          return "ERROR_UNABLE_TO_REMOVE_REPLACED";  // ERROR_UNABLE_TO_REMOVE_REPLACED
        case -0x7ff8fb68:
switchD_14000356c_caseD_80070498:
          return "ERROR_UNABLE_TO_MOVE_REPLACEMENT";  // ERROR_UNABLE_TO_MOVE_REPLACEMENT
        case -0x7ff8fb67:
switchD_14000356c_caseD_80070499:
          return "ERROR_UNABLE_TO_MOVE_REPLACEMENT_2";  // ERROR_UNABLE_TO_MOVE_REPLACEMENT_2
        case -0x7ff8fb66:
switchD_14000356c_caseD_8007049a:
          return "ERROR_JOURNAL_DELETE_IN_PROGRESS";  // ERROR_JOURNAL_DELETE_IN_PROGRESS
        case -0x7ff8fb65:
switchD_14000356c_caseD_8007049b:
          return "ERROR_JOURNAL_NOT_ACTIVE";  // ERROR_JOURNAL_NOT_ACTIVE
        case -0x7ff8fb64:
switchD_14000356c_caseD_8007049c:
          return "ERROR_POTENTIAL_FILE_FOUND";  // ERROR_POTENTIAL_FILE_FOUND
        case -0x7ff8fb63:
switchD_14000356c_caseD_8007049d:
          return "ERROR_JOURNAL_ENTRY_DELETED";  // ERROR_JOURNAL_ENTRY_DELETED
        case -0x7ff8fb50:
switchD_14000356c_caseD_800704b0:
          return "ERROR_BAD_DEVICE";  // ERROR_BAD_DEVICE
        case -0x7ff8fb4f:
switchD_14000356c_caseD_800704b1:
          return "ERROR_CONNECTION_UNAVAIL";  // ERROR_CONNECTION_UNAVAIL
        case -0x7ff8fb4e:
switchD_14000356c_caseD_800704b2:
          return "ERROR_DEVICE_ALREADY_REMEMBERED";  // ERROR_DEVICE_ALREADY_REMEMBERED
        case -0x7ff8fb4d:
switchD_14000356c_caseD_800704b3:
          return "ERROR_NO_NET_OR_BAD_PATH";  // ERROR_NO_NET_OR_BAD_PATH
        case -0x7ff8fb4c:
switchD_14000356c_caseD_800704b4:
          return "ERROR_BAD_PROVIDER";  // ERROR_BAD_PROVIDER
        case -0x7ff8fb4b:
switchD_14000356c_caseD_800704b5:
          return "ERROR_CANNOT_OPEN_PROFILE";  // ERROR_CANNOT_OPEN_PROFILE
        case -0x7ff8fb4a:
switchD_14000356c_caseD_800704b6:
          return "ERROR_BAD_PROFILE";  // ERROR_BAD_PROFILE
        case -0x7ff8fb49:
switchD_14000356c_caseD_800704b7:
          return "ERROR_NOT_CONTAINER";  // ERROR_NOT_CONTAINER
        case -0x7ff8fb48:
switchD_14000356c_caseD_800704b8:
          return "ERROR_EXTENDED_ERROR";  // ERROR_EXTENDED_ERROR
        case -0x7ff8fb47:
switchD_14000356c_caseD_800704b9:
          return "ERROR_INVALID_GROUPNAME";  // ERROR_INVALID_GROUPNAME
        case -0x7ff8fb46:
switchD_14000356c_caseD_800704ba:
          return "ERROR_INVALID_COMPUTERNAME";  // ERROR_INVALID_COMPUTERNAME
        case -0x7ff8fb45:
switchD_14000356c_caseD_800704bb:
          return "ERROR_INVALID_EVENTNAME";  // ERROR_INVALID_EVENTNAME
        case -0x7ff8fb44:
switchD_14000356c_caseD_800704bc:
          return "ERROR_INVALID_DOMAINNAME";  // ERROR_INVALID_DOMAINNAME
        case -0x7ff8fb43:
switchD_14000356c_caseD_800704bd:
          return "ERROR_INVALID_SERVICENAME";  // ERROR_INVALID_SERVICENAME
        case -0x7ff8fb42:
switchD_14000356c_caseD_800704be:
          return "ERROR_INVALID_NETNAME";  // ERROR_INVALID_NETNAME
        case -0x7ff8fb41:
switchD_14000356c_caseD_800704bf:
          return "ERROR_INVALID_SHARENAME";  // ERROR_INVALID_SHARENAME
        case -0x7ff8fb40:
switchD_14000356c_caseD_800704c0:
          return "ERROR_INVALID_PASSWORDNAME";  // ERROR_INVALID_PASSWORDNAME
        case -0x7ff8fb3f:
switchD_14000356c_caseD_800704c1:
          return "ERROR_INVALID_MESSAGENAME";  // ERROR_INVALID_MESSAGENAME
        case -0x7ff8fb3e:
switchD_14000356c_caseD_800704c2:
          return "ERROR_INVALID_MESSAGEDEST";  // ERROR_INVALID_MESSAGEDEST
        case -0x7ff8fb3d:
switchD_14000356c_caseD_800704c3:
          return "ERROR_SESSION_CREDENTIAL_CONFLICT";  // ERROR_SESSION_CREDENTIAL_CONFLICT
        case -0x7ff8fb3c:
switchD_14000356c_caseD_800704c4:
          return "ERROR_REMOTE_SESSION_LIMIT_EXCEEDED";  // ERROR_REMOTE_SESSION_LIMIT_EXCEEDED
        case -0x7ff8fb3b:
switchD_14000356c_caseD_800704c5:
          return "ERROR_DUP_DOMAINNAME";  // ERROR_DUP_DOMAINNAME
        case -0x7ff8fb3a:
switchD_14000356c_caseD_800704c6:
          return "ERROR_NO_NETWORK";  // ERROR_NO_NETWORK
        case -0x7ff8fb39:
switchD_14000356c_caseD_800704c7:
          return "ERROR_CANCELLED";  // ERROR_CANCELLED
        case -0x7ff8fb38:
switchD_14000356c_caseD_800704c8:
          return "ERROR_USER_MAPPED_FILE";  // ERROR_USER_MAPPED_FILE
        case -0x7ff8fb37:
switchD_14000356c_caseD_800704c9:
          return "ERROR_CONNECTION_REFUSED";  // ERROR_CONNECTION_REFUSED
        case -0x7ff8fb36:
switchD_14000356c_caseD_800704ca:
          return "ERROR_GRACEFUL_DISCONNECT";  // ERROR_GRACEFUL_DISCONNECT
        case -0x7ff8fb35:
switchD_14000356c_caseD_800704cb:
          return "ERROR_ADDRESS_ALREADY_ASSOCIATED";  // ERROR_ADDRESS_ALREADY_ASSOCIATED
        case -0x7ff8fb34:
switchD_14000356c_caseD_800704cc:
          return "ERROR_ADDRESS_NOT_ASSOCIATED";  // ERROR_ADDRESS_NOT_ASSOCIATED
        case -0x7ff8fb33:
switchD_14000356c_caseD_800704cd:
          return "ERROR_CONNECTION_INVALID";  // ERROR_CONNECTION_INVALID
        case -0x7ff8fb32:
switchD_14000356c_caseD_800704ce:
          return "ERROR_CONNECTION_ACTIVE";  // ERROR_CONNECTION_ACTIVE
        case -0x7ff8fb31:
switchD_14000356c_caseD_800704cf:
          return "ERROR_NETWORK_UNREACHABLE";  // ERROR_NETWORK_UNREACHABLE
        case -0x7ff8fb30:
switchD_14000356c_caseD_800704d0:
          return "ERROR_HOST_UNREACHABLE";  // ERROR_HOST_UNREACHABLE
        case -0x7ff8fb2f:
switchD_14000356c_caseD_800704d1:
          return "ERROR_PROTOCOL_UNREACHABLE";  // ERROR_PROTOCOL_UNREACHABLE
        case -0x7ff8fb2e:
switchD_14000356c_caseD_800704d2:
          return "ERROR_PORT_UNREACHABLE";  // ERROR_PORT_UNREACHABLE
        case -0x7ff8fb2d:
switchD_14000356c_caseD_800704d3:
          return "ERROR_REQUEST_ABORTED";  // ERROR_REQUEST_ABORTED
        case -0x7ff8fb2c:
switchD_14000356c_caseD_800704d4:
          return "ERROR_CONNECTION_ABORTED";  // ERROR_CONNECTION_ABORTED
        case -0x7ff8fb2b:
switchD_14000356c_caseD_800704d5:
          return "ERROR_RETRY";  // ERROR_RETRY
        case -0x7ff8fb2a:
switchD_14000356c_caseD_800704d6:
          return "ERROR_CONNECTION_COUNT_LIMIT";  // ERROR_CONNECTION_COUNT_LIMIT
        case -0x7ff8fb29:
switchD_14000356c_caseD_800704d7:
          return "ERROR_LOGIN_TIME_RESTRICTION";  // ERROR_LOGIN_TIME_RESTRICTION
        case -0x7ff8fb28:
switchD_14000356c_caseD_800704d8:
          return "ERROR_LOGIN_WKSTA_RESTRICTION";  // ERROR_LOGIN_WKSTA_RESTRICTION
        case -0x7ff8fb27:
switchD_14000356c_caseD_800704d9:
          return "ERROR_INCORRECT_ADDRESS";  // ERROR_INCORRECT_ADDRESS
        case -0x7ff8fb26:
switchD_14000356c_caseD_800704da:
          return "ERROR_ALREADY_REGISTERED";  // ERROR_ALREADY_REGISTERED
        case -0x7ff8fb25:
switchD_14000356c_caseD_800704db:
          return "ERROR_SERVICE_NOT_FOUND";  // ERROR_SERVICE_NOT_FOUND
        case -0x7ff8fb24:
switchD_14000356c_caseD_800704dc:
          return "ERROR_NOT_AUTHENTICATED";  // ERROR_NOT_AUTHENTICATED
        case -0x7ff8fb23:
switchD_14000356c_caseD_800704dd:
          return "ERROR_NOT_LOGGED_ON";  // ERROR_NOT_LOGGED_ON
        case -0x7ff8fb22:
switchD_14000356c_caseD_800704de:
          return "ERROR_CONTINUE";  // ERROR_CONTINUE
        case -0x7ff8fb21:
switchD_14000356c_caseD_800704df:
          return "ERROR_ALREADY_INITIALIZED & DIERR_ALREADYINITIALIZED";  // ERROR_ALREADY_INITIALIZED & DIERR_ALREADYINITIALIZED
        case -0x7ff8fb20:
switchD_14000356c_caseD_800704e0:
          return "ERROR_NO_MORE_DEVICES";  // ERROR_NO_MORE_DEVICES
        case -0x7ff8fb1f:
switchD_14000356c_caseD_800704e1:
          return "ERROR_NO_SUCH_SITE";  // ERROR_NO_SUCH_SITE
        case -0x7ff8fb1e:
switchD_14000356c_caseD_800704e2:
          return "ERROR_DOMAIN_CONTROLLER_EXISTS";  // ERROR_DOMAIN_CONTROLLER_EXISTS
        case -0x7ff8fb1d:
switchD_14000356c_caseD_800704e3:
          return "ERROR_ONLY_IF_CONNECTED";  // ERROR_ONLY_IF_CONNECTED
        case -0x7ff8fb1c:
switchD_14000356c_caseD_800704e4:
          return "ERROR_OVERRIDE_NOCHANGES";  // ERROR_OVERRIDE_NOCHANGES
        case -0x7ff8fb1b:
switchD_14000356c_caseD_800704e5:
          return "ERROR_BAD_USER_PROFILE";  // ERROR_BAD_USER_PROFILE
        case -0x7ff8fb1a:
switchD_14000356c_caseD_800704e6:
          return "ERROR_NOT_SUPPORTED_ON_SBS";  // ERROR_NOT_SUPPORTED_ON_SBS
        case -0x7ff8fb19:
switchD_14000356c_caseD_800704e7:
          return "ERROR_SERVER_SHUTDOWN_IN_PROGRESS";  // ERROR_SERVER_SHUTDOWN_IN_PROGRESS
        case -0x7ff8fb18:
switchD_14000356c_caseD_800704e8:
          return "ERROR_HOST_DOWN";  // ERROR_HOST_DOWN
        case -0x7ff8fb17:
switchD_14000356c_caseD_800704e9:
          return "ERROR_NON_ACCOUNT_SID";  // ERROR_NON_ACCOUNT_SID
        case -0x7ff8fb16:
switchD_14000356c_caseD_800704ea:
          return "ERROR_NON_DOMAIN_SID";  // ERROR_NON_DOMAIN_SID
        case -0x7ff8fb15:
switchD_14000356c_caseD_800704eb:
          return "ERROR_APPHELP_BLOCK";  // ERROR_APPHELP_BLOCK
        case -0x7ff8fb14:
switchD_14000356c_caseD_800704ec:
          return "ERROR_ACCESS_DISABLED_BY_POLICY";  // ERROR_ACCESS_DISABLED_BY_POLICY
        case -0x7ff8fb13:
switchD_14000356c_caseD_800704ed:
          return "ERROR_REG_NAT_CONSUMPTION";  // ERROR_REG_NAT_CONSUMPTION
        case -0x7ff8fb12:
switchD_14000356c_caseD_800704ee:
          return "ERROR_CSCSHARE_OFFLINE";  // ERROR_CSCSHARE_OFFLINE
        case -0x7ff8fb11:
switchD_14000356c_caseD_800704ef:
          return "ERROR_PKINIT_FAILURE";  // ERROR_PKINIT_FAILURE
        case -0x7ff8fb10:
switchD_14000356c_caseD_800704f0:
          return "ERROR_SMARTCARD_SUBSYSTEM_FAILURE";  // ERROR_SMARTCARD_SUBSYSTEM_FAILURE
        case -0x7ff8fb0f:
switchD_14000356c_caseD_800704f1:
          return "ERROR_DOWNGRADE_DETECTED";  // ERROR_DOWNGRADE_DETECTED
        case -0x7ff8fb09:
switchD_14000356c_caseD_800704f7:
          return "ERROR_MACHINE_LOCKED";  // ERROR_MACHINE_LOCKED
        case -0x7ff8fb07:
switchD_14000356c_caseD_800704f9:
          return "ERROR_CALLBACK_SUPPLIED_INVALID_DATA";  // ERROR_CALLBACK_SUPPLIED_INVALID_DATA
        case -0x7ff8fb06:
switchD_14000356c_caseD_800704fa:
          return "ERROR_SYNC_FOREGROUND_REFRESH_REQUIRED";  // ERROR_SYNC_FOREGROUND_REFRESH_REQUIRED
        case -0x7ff8fb05:
switchD_14000356c_caseD_800704fb:
          return "ERROR_DRIVER_BLOCKED";  // ERROR_DRIVER_BLOCKED
        case -0x7ff8fb04:
switchD_14000356c_caseD_800704fc:
          return "ERROR_INVALID_IMPORT_OF_NON_DLL";  // ERROR_INVALID_IMPORT_OF_NON_DLL
        case -0x7ff8faec:
switchD_14000356c_caseD_80070514:
          return "ERROR_NOT_ALL_ASSIGNED";  // ERROR_NOT_ALL_ASSIGNED
        case -0x7ff8faeb:
switchD_14000356c_caseD_80070515:
          return "ERROR_SOME_NOT_MAPPED";  // ERROR_SOME_NOT_MAPPED
        case -0x7ff8faea:
switchD_14000356c_caseD_80070516:
          return "ERROR_NO_QUOTAS_FOR_ACCOUNT";  // ERROR_NO_QUOTAS_FOR_ACCOUNT
        case -0x7ff8fae9:
switchD_14000356c_caseD_80070517:
          return "ERROR_LOCAL_USER_SESSION_KEY";  // ERROR_LOCAL_USER_SESSION_KEY
        case -0x7ff8fae8:
switchD_14000356c_caseD_80070518:
          return "ERROR_NULL_LM_PASSWORD";  // ERROR_NULL_LM_PASSWORD
        case -0x7ff8fae7:
switchD_14000356c_caseD_80070519:
          return "ERROR_UNKNOWN_REVISION";  // ERROR_UNKNOWN_REVISION
        case -0x7ff8fae6:
switchD_14000356c_caseD_8007051a:
          return "ERROR_REVISION_MISMATCH";  // ERROR_REVISION_MISMATCH
        case -0x7ff8fae5:
switchD_14000356c_caseD_8007051b:
          return "ERROR_INVALID_OWNER";  // ERROR_INVALID_OWNER
        case -0x7ff8fae4:
switchD_14000356c_caseD_8007051c:
          return "ERROR_INVALID_PRIMARY_GROUP";  // ERROR_INVALID_PRIMARY_GROUP
        case -0x7ff8fae3:
switchD_14000356c_caseD_8007051d:
          return "ERROR_NO_IMPERSONATION_TOKEN";  // ERROR_NO_IMPERSONATION_TOKEN
        case -0x7ff8fae2:
switchD_14000356c_caseD_8007051e:
          return "ERROR_CANT_DISABLE_MANDATORY";  // ERROR_CANT_DISABLE_MANDATORY
        case -0x7ff8fae1:
switchD_14000356c_caseD_8007051f:
          return "ERROR_NO_LOGON_SERVERS";  // ERROR_NO_LOGON_SERVERS
        case -0x7ff8fae0:
switchD_14000356c_caseD_80070520:
          return "ERROR_NO_SUCH_LOGON_SESSION";  // ERROR_NO_SUCH_LOGON_SESSION
        case -0x7ff8fadf:
switchD_14000356c_caseD_80070521:
          return "ERROR_NO_SUCH_PRIVILEGE";  // ERROR_NO_SUCH_PRIVILEGE
        case -0x7ff8fade:
switchD_14000356c_caseD_80070522:
          return "ERROR_PRIVILEGE_NOT_HELD";  // ERROR_PRIVILEGE_NOT_HELD
        case -0x7ff8fadd:
switchD_14000356c_caseD_80070523:
          return "ERROR_INVALID_ACCOUNT_NAME";  // ERROR_INVALID_ACCOUNT_NAME
        case -0x7ff8fadc:
switchD_14000356c_caseD_80070524:
          return "ERROR_USER_EXISTS";  // ERROR_USER_EXISTS
        case -0x7ff8fadb:
switchD_14000356c_caseD_80070525:
          return "ERROR_NO_SUCH_USER";  // ERROR_NO_SUCH_USER
        case -0x7ff8fada:
switchD_14000356c_caseD_80070526:
          return "ERROR_GROUP_EXISTS";  // ERROR_GROUP_EXISTS
        case -0x7ff8fad9:
switchD_14000356c_caseD_80070527:
          return "ERROR_NO_SUCH_GROUP";  // ERROR_NO_SUCH_GROUP
        case -0x7ff8fad8:
switchD_14000356c_caseD_80070528:
          return "ERROR_MEMBER_IN_GROUP";  // ERROR_MEMBER_IN_GROUP
        case -0x7ff8fad7:
switchD_14000356c_caseD_80070529:
          return "ERROR_MEMBER_NOT_IN_GROUP";  // ERROR_MEMBER_NOT_IN_GROUP
        case -0x7ff8fad6:
switchD_14000356c_caseD_8007052a:
          return "ERROR_LAST_ADMIN";  // ERROR_LAST_ADMIN
        case -0x7ff8fad5:
switchD_14000356c_caseD_8007052b:
          return "ERROR_WRONG_PASSWORD";  // ERROR_WRONG_PASSWORD
        case -0x7ff8fad4:
switchD_14000356c_caseD_8007052c:
          return "ERROR_ILL_FORMED_PASSWORD";  // ERROR_ILL_FORMED_PASSWORD
        case -0x7ff8fad3:
switchD_14000356c_caseD_8007052d:
          return "ERROR_PASSWORD_RESTRICTION";  // ERROR_PASSWORD_RESTRICTION
        case -0x7ff8fad2:
switchD_14000356c_caseD_8007052e:
          return "ERROR_LOGON_FAILURE";  // ERROR_LOGON_FAILURE
        case -0x7ff8fad1:
switchD_14000356c_caseD_8007052f:
          return "ERROR_ACCOUNT_RESTRICTION";  // ERROR_ACCOUNT_RESTRICTION
        case -0x7ff8fad0:
switchD_14000356c_caseD_80070530:
          return "ERROR_INVALID_LOGON_HOURS";  // ERROR_INVALID_LOGON_HOURS
        case -0x7ff8facf:
switchD_14000356c_caseD_80070531:
          return "ERROR_INVALID_WORKSTATION";  // ERROR_INVALID_WORKSTATION
        case -0x7ff8face:
switchD_14000356c_caseD_80070532:
          return "ERROR_PASSWORD_EXPIRED";  // ERROR_PASSWORD_EXPIRED
        case -0x7ff8facd:
switchD_14000356c_caseD_80070533:
          return "ERROR_ACCOUNT_DISABLED";  // ERROR_ACCOUNT_DISABLED
        case -0x7ff8facc:
switchD_14000356c_caseD_80070534:
          return "ERROR_NONE_MAPPED";  // ERROR_NONE_MAPPED
        case -0x7ff8facb:
switchD_14000356c_caseD_80070535:
          return "ERROR_TOO_MANY_LUIDS_REQUESTED";  // ERROR_TOO_MANY_LUIDS_REQUESTED
        case -0x7ff8faca:
switchD_14000356c_caseD_80070536:
          return "ERROR_LUIDS_EXHAUSTED";  // ERROR_LUIDS_EXHAUSTED
        case -0x7ff8fac9:
switchD_14000356c_caseD_80070537:
          return "ERROR_INVALID_SUB_AUTHORITY";  // ERROR_INVALID_SUB_AUTHORITY
        case -0x7ff8fac8:
switchD_14000356c_caseD_80070538:
          return "ERROR_INVALID_ACL";  // ERROR_INVALID_ACL
        case -0x7ff8fac7:
switchD_14000356c_caseD_80070539:
          return "ERROR_INVALID_SID";  // ERROR_INVALID_SID
        case -0x7ff8fac6:
switchD_14000356c_caseD_8007053a:
          return "ERROR_INVALID_SECURITY_DESCR";  // ERROR_INVALID_SECURITY_DESCR
        case -0x7ff8fac4:
switchD_14000356c_caseD_8007053c:
          return "ERROR_BAD_INHERITANCE_ACL";  // ERROR_BAD_INHERITANCE_ACL
        case -0x7ff8fac3:
switchD_14000356c_caseD_8007053d:
          return "ERROR_SERVER_DISABLED";  // ERROR_SERVER_DISABLED
        case -0x7ff8fac2:
switchD_14000356c_caseD_8007053e:
          return "ERROR_SERVER_NOT_DISABLED";  // ERROR_SERVER_NOT_DISABLED
        case -0x7ff8fac1:
switchD_14000356c_caseD_8007053f:
          return "ERROR_INVALID_ID_AUTHORITY";  // ERROR_INVALID_ID_AUTHORITY
        case -0x7ff8fac0:
switchD_14000356c_caseD_80070540:
          return "ERROR_ALLOTTED_SPACE_EXCEEDED";  // ERROR_ALLOTTED_SPACE_EXCEEDED
        case -0x7ff8fabf:
switchD_14000356c_caseD_80070541:
          return "ERROR_INVALID_GROUP_ATTRIBUTES";  // ERROR_INVALID_GROUP_ATTRIBUTES
        case -0x7ff8fabe:
switchD_14000356c_caseD_80070542:
          return "ERROR_BAD_IMPERSONATION_LEVEL";  // ERROR_BAD_IMPERSONATION_LEVEL
        case -0x7ff8fabd:
switchD_14000356c_caseD_80070543:
          return "ERROR_CANT_OPEN_ANONYMOUS";  // ERROR_CANT_OPEN_ANONYMOUS
        case -0x7ff8fabc:
switchD_14000356c_caseD_80070544:
          return "ERROR_BAD_VALIDATION_CLASS";  // ERROR_BAD_VALIDATION_CLASS
        case -0x7ff8fabb:
switchD_14000356c_caseD_80070545:
          return "ERROR_BAD_TOKEN_TYPE";  // ERROR_BAD_TOKEN_TYPE
        case -0x7ff8faba:
switchD_14000356c_caseD_80070546:
          return "ERROR_NO_SECURITY_ON_OBJECT";  // ERROR_NO_SECURITY_ON_OBJECT
        case -0x7ff8fab9:
switchD_14000356c_caseD_80070547:
          return "ERROR_CANT_ACCESS_DOMAIN_INFO";  // ERROR_CANT_ACCESS_DOMAIN_INFO
        case -0x7ff8fab8:
switchD_14000356c_caseD_80070548:
          return "ERROR_INVALID_SERVER_STATE";  // ERROR_INVALID_SERVER_STATE
        case -0x7ff8fab7:
switchD_14000356c_caseD_80070549:
          return "ERROR_INVALID_DOMAIN_STATE";  // ERROR_INVALID_DOMAIN_STATE
        case -0x7ff8fab6:
switchD_14000356c_caseD_8007054a:
          return "ERROR_INVALID_DOMAIN_ROLE";  // ERROR_INVALID_DOMAIN_ROLE
        case -0x7ff8fab5:
switchD_14000356c_caseD_8007054b:
          return "ERROR_NO_SUCH_DOMAIN";  // ERROR_NO_SUCH_DOMAIN
        case -0x7ff8fab4:
switchD_14000356c_caseD_8007054c:
          return "ERROR_DOMAIN_EXISTS";  // ERROR_DOMAIN_EXISTS
        case -0x7ff8fab3:
switchD_14000356c_caseD_8007054d:
          return "ERROR_DOMAIN_LIMIT_EXCEEDED";  // ERROR_DOMAIN_LIMIT_EXCEEDED
        case -0x7ff8fab2:
switchD_14000356c_caseD_8007054e:
          return "ERROR_INTERNAL_DB_CORRUPTION";  // ERROR_INTERNAL_DB_CORRUPTION
        case -0x7ff8fab1:
switchD_14000356c_caseD_8007054f:
          return "ERROR_INTERNAL_ERROR";  // ERROR_INTERNAL_ERROR
        case -0x7ff8fab0:
switchD_14000356c_caseD_80070550:
          return "ERROR_GENERIC_NOT_MAPPED";  // ERROR_GENERIC_NOT_MAPPED
        case -0x7ff8faaf:
switchD_14000356c_caseD_80070551:
          return "ERROR_BAD_DESCRIPTOR_FORMAT";  // ERROR_BAD_DESCRIPTOR_FORMAT
        case -0x7ff8faae:
switchD_14000356c_caseD_80070552:
          return "ERROR_NOT_LOGON_PROCESS";  // ERROR_NOT_LOGON_PROCESS
        case -0x7ff8faad:
switchD_14000356c_caseD_80070553:
          return "ERROR_LOGON_SESSION_EXISTS";  // ERROR_LOGON_SESSION_EXISTS
        case -0x7ff8faac:
switchD_14000356c_caseD_80070554:
          return "ERROR_NO_SUCH_PACKAGE";  // ERROR_NO_SUCH_PACKAGE
        case -0x7ff8faab:
switchD_14000356c_caseD_80070555:
          return "ERROR_BAD_LOGON_SESSION_STATE";  // ERROR_BAD_LOGON_SESSION_STATE
        case -0x7ff8faaa:
switchD_14000356c_caseD_80070556:
          return "ERROR_LOGON_SESSION_COLLISION";  // ERROR_LOGON_SESSION_COLLISION
        case -0x7ff8faa9:
switchD_14000356c_caseD_80070557:
          return "ERROR_INVALID_LOGON_TYPE";  // ERROR_INVALID_LOGON_TYPE
        case -0x7ff8faa8:
switchD_14000356c_caseD_80070558:
          return "ERROR_CANNOT_IMPERSONATE";  // ERROR_CANNOT_IMPERSONATE
        case -0x7ff8faa7:
switchD_14000356c_caseD_80070559:
          return "ERROR_RXACT_INVALID_STATE";  // ERROR_RXACT_INVALID_STATE
        case -0x7ff8faa6:
switchD_14000356c_caseD_8007055a:
          return "ERROR_RXACT_COMMIT_FAILURE";  // ERROR_RXACT_COMMIT_FAILURE
        case -0x7ff8faa5:
switchD_14000356c_caseD_8007055b:
          return "ERROR_SPECIAL_ACCOUNT";  // ERROR_SPECIAL_ACCOUNT
        case -0x7ff8faa4:
switchD_14000356c_caseD_8007055c:
          return "ERROR_SPECIAL_GROUP";  // ERROR_SPECIAL_GROUP
        case -0x7ff8faa3:
switchD_14000356c_caseD_8007055d:
          return "ERROR_SPECIAL_USER";  // ERROR_SPECIAL_USER
        case -0x7ff8faa2:
switchD_14000356c_caseD_8007055e:
          return "ERROR_MEMBERS_PRIMARY_GROUP";  // ERROR_MEMBERS_PRIMARY_GROUP
        case -0x7ff8faa1:
switchD_14000356c_caseD_8007055f:
          return "ERROR_TOKEN_ALREADY_IN_USE";  // ERROR_TOKEN_ALREADY_IN_USE
        case -0x7ff8faa0:
switchD_14000356c_caseD_80070560:
          return "ERROR_NO_SUCH_ALIAS";  // ERROR_NO_SUCH_ALIAS
        case -0x7ff8fa9f:
switchD_14000356c_caseD_80070561:
          return "ERROR_MEMBER_NOT_IN_ALIAS";  // ERROR_MEMBER_NOT_IN_ALIAS
        case -0x7ff8fa9e:
switchD_14000356c_caseD_80070562:
          return "ERROR_MEMBER_IN_ALIAS";  // ERROR_MEMBER_IN_ALIAS
        case -0x7ff8fa9d:
switchD_14000356c_caseD_80070563:
          return "ERROR_ALIAS_EXISTS";  // ERROR_ALIAS_EXISTS
        case -0x7ff8fa9c:
switchD_14000356c_caseD_80070564:
          return "ERROR_LOGON_NOT_GRANTED";  // ERROR_LOGON_NOT_GRANTED
        case -0x7ff8fa9b:
switchD_14000356c_caseD_80070565:
          return "ERROR_TOO_MANY_SECRETS";  // ERROR_TOO_MANY_SECRETS
        case -0x7ff8fa9a:
switchD_14000356c_caseD_80070566:
          return "ERROR_SECRET_TOO_LONG";  // ERROR_SECRET_TOO_LONG
        case -0x7ff8fa99:
switchD_14000356c_caseD_80070567:
          return "ERROR_INTERNAL_DB_ERROR";  // ERROR_INTERNAL_DB_ERROR
        case -0x7ff8fa98:
switchD_14000356c_caseD_80070568:
          return "ERROR_TOO_MANY_CONTEXT_IDS";  // ERROR_TOO_MANY_CONTEXT_IDS
        case -0x7ff8fa97:
switchD_14000356c_caseD_80070569:
          return "ERROR_LOGON_TYPE_NOT_GRANTED";  // ERROR_LOGON_TYPE_NOT_GRANTED
        case -0x7ff8fa96:
switchD_14000356c_caseD_8007056a:
          return "ERROR_NT_CROSS_ENCRYPTION_REQUIRED";  // ERROR_NT_CROSS_ENCRYPTION_REQUIRED
        case -0x7ff8fa95:
switchD_14000356c_caseD_8007056b:
          return "ERROR_NO_SUCH_MEMBER";  // ERROR_NO_SUCH_MEMBER
        case -0x7ff8fa94:
switchD_14000356c_caseD_8007056c:
          return "ERROR_INVALID_MEMBER";  // ERROR_INVALID_MEMBER
        case -0x7ff8fa93:
switchD_14000356c_caseD_8007056d:
          return "ERROR_TOO_MANY_SIDS";  // ERROR_TOO_MANY_SIDS
        case -0x7ff8fa92:
switchD_14000356c_caseD_8007056e:
          return "ERROR_LM_CROSS_ENCRYPTION_REQUIRED";  // ERROR_LM_CROSS_ENCRYPTION_REQUIRED
        case -0x7ff8fa91:
switchD_14000356c_caseD_8007056f:
          return "ERROR_NO_INHERITANCE";  // ERROR_NO_INHERITANCE
        case -0x7ff8fa90:
switchD_14000356c_caseD_80070570:
          return "ERROR_FILE_CORRUPT";  // ERROR_FILE_CORRUPT
        case -0x7ff8fa8f:
switchD_14000356c_caseD_80070571:
          return "ERROR_DISK_CORRUPT";  // ERROR_DISK_CORRUPT
        case -0x7ff8fa8e:
switchD_14000356c_caseD_80070572:
          return "ERROR_NO_USER_SESSION_KEY";  // ERROR_NO_USER_SESSION_KEY
        case -0x7ff8fa8d:
switchD_14000356c_caseD_80070573:
          return "ERROR_LICENSE_QUOTA_EXCEEDED";  // ERROR_LICENSE_QUOTA_EXCEEDED
        case -0x7ff8fa8c:
switchD_14000356c_caseD_80070574:
          return "ERROR_WRONG_TARGET_NAME";  // ERROR_WRONG_TARGET_NAME
        case -0x7ff8fa8b:
switchD_14000356c_caseD_80070575:
          return "ERROR_MUTUAL_AUTH_FAILED";  // ERROR_MUTUAL_AUTH_FAILED
        case -0x7ff8fa8a:
switchD_14000356c_caseD_80070576:
          return "ERROR_TIME_SKEW";  // ERROR_TIME_SKEW
        case -0x7ff8fa89:
switchD_14000356c_caseD_80070577:
          return "ERROR_CURRENT_DOMAIN_NOT_ALLOWED";  // ERROR_CURRENT_DOMAIN_NOT_ALLOWED
        case -0x7ff8fa88:
switchD_14000356c_caseD_80070578:
          return "ERROR_INVALID_WINDOW_HANDLE";  // ERROR_INVALID_WINDOW_HANDLE
        case -0x7ff8fa87:
switchD_14000356c_caseD_80070579:
          return "ERROR_INVALID_MENU_HANDLE";  // ERROR_INVALID_MENU_HANDLE
        case -0x7ff8fa86:
switchD_14000356c_caseD_8007057a:
          return "ERROR_INVALID_CURSOR_HANDLE";  // ERROR_INVALID_CURSOR_HANDLE
        case -0x7ff8fa85:
switchD_14000356c_caseD_8007057b:
          return "ERROR_INVALID_ACCEL_HANDLE";  // ERROR_INVALID_ACCEL_HANDLE
        case -0x7ff8fa84:
switchD_14000356c_caseD_8007057c:
          return "ERROR_INVALID_HOOK_HANDLE";  // ERROR_INVALID_HOOK_HANDLE
        case -0x7ff8fa83:
switchD_14000356c_caseD_8007057d:
          return "ERROR_INVALID_DWP_HANDLE";  // ERROR_INVALID_DWP_HANDLE
        case -0x7ff8fa82:
switchD_14000356c_caseD_8007057e:
          return "ERROR_TLW_WITH_WSCHILD";  // ERROR_TLW_WITH_WSCHILD
        case -0x7ff8fa81:
switchD_14000356c_caseD_8007057f:
          return "ERROR_CANNOT_FIND_WND_CLASS";  // ERROR_CANNOT_FIND_WND_CLASS
        case -0x7ff8fa80:
switchD_14000356c_caseD_80070580:
          return "ERROR_WINDOW_OF_OTHER_THREAD";  // ERROR_WINDOW_OF_OTHER_THREAD
        case -0x7ff8fa7f:
switchD_14000356c_caseD_80070581:
          return "ERROR_HOTKEY_ALREADY_REGISTERED";  // ERROR_HOTKEY_ALREADY_REGISTERED
        case -0x7ff8fa7e:
switchD_14000356c_caseD_80070582:
          return "ERROR_CLASS_ALREADY_EXISTS";  // ERROR_CLASS_ALREADY_EXISTS
        case -0x7ff8fa7d:
switchD_14000356c_caseD_80070583:
          return "ERROR_CLASS_DOES_NOT_EXIST";  // ERROR_CLASS_DOES_NOT_EXIST
        case -0x7ff8fa7c:
switchD_14000356c_caseD_80070584:
          return "ERROR_CLASS_HAS_WINDOWS";  // ERROR_CLASS_HAS_WINDOWS
        case -0x7ff8fa7b:
switchD_14000356c_caseD_80070585:
          return "ERROR_INVALID_INDEX";  // ERROR_INVALID_INDEX
        case -0x7ff8fa7a:
switchD_14000356c_caseD_80070586:
          return "ERROR_INVALID_ICON_HANDLE";  // ERROR_INVALID_ICON_HANDLE
        case -0x7ff8fa79:
switchD_14000356c_caseD_80070587:
          return "ERROR_PRIVATE_DIALOG_INDEX";  // ERROR_PRIVATE_DIALOG_INDEX
        case -0x7ff8fa78:
switchD_14000356c_caseD_80070588:
          return "ERROR_LISTBOX_ID_NOT_FOUND";  // ERROR_LISTBOX_ID_NOT_FOUND
        case -0x7ff8fa77:
switchD_14000356c_caseD_80070589:
          return "ERROR_NO_WILDCARD_CHARACTERS";  // ERROR_NO_WILDCARD_CHARACTERS
        case -0x7ff8fa76:
switchD_14000356c_caseD_8007058a:
          return "ERROR_CLIPBOARD_NOT_OPEN";  // ERROR_CLIPBOARD_NOT_OPEN
        case -0x7ff8fa75:
switchD_14000356c_caseD_8007058b:
          return "ERROR_HOTKEY_NOT_REGISTERED";  // ERROR_HOTKEY_NOT_REGISTERED
        case -0x7ff8fa74:
switchD_14000356c_caseD_8007058c:
          return "ERROR_WINDOW_NOT_DIALOG";  // ERROR_WINDOW_NOT_DIALOG
        case -0x7ff8fa73:
switchD_14000356c_caseD_8007058d:
          return "ERROR_CONTROL_ID_NOT_FOUND";  // ERROR_CONTROL_ID_NOT_FOUND
        case -0x7ff8fa72:
switchD_14000356c_caseD_8007058e:
          return "ERROR_INVALID_COMBOBOX_MESSAGE";  // ERROR_INVALID_COMBOBOX_MESSAGE
        case -0x7ff8fa71:
switchD_14000356c_caseD_8007058f:
          return "ERROR_WINDOW_NOT_COMBOBOX";  // ERROR_WINDOW_NOT_COMBOBOX
        case -0x7ff8fa70:
switchD_14000356c_caseD_80070590:
          return "ERROR_INVALID_EDIT_HEIGHT";  // ERROR_INVALID_EDIT_HEIGHT
        case -0x7ff8fa6f:
switchD_14000356c_caseD_80070591:
          return "ERROR_DC_NOT_FOUND";  // ERROR_DC_NOT_FOUND
        case -0x7ff8fa6e:
switchD_14000356c_caseD_80070592:
          return "ERROR_INVALID_HOOK_FILTER";  // ERROR_INVALID_HOOK_FILTER
        case -0x7ff8fa6d:
switchD_14000356c_caseD_80070593:
          return "ERROR_INVALID_FILTER_PROC";  // ERROR_INVALID_FILTER_PROC
        case -0x7ff8fa6c:
switchD_14000356c_caseD_80070594:
          return "ERROR_HOOK_NEEDS_HMOD";  // ERROR_HOOK_NEEDS_HMOD
        case -0x7ff8fa6b:
switchD_14000356c_caseD_80070595:
          return "ERROR_GLOBAL_ONLY_HOOK";  // ERROR_GLOBAL_ONLY_HOOK
        case -0x7ff8fa6a:
switchD_14000356c_caseD_80070596:
          return "ERROR_JOURNAL_HOOK_SET";  // ERROR_JOURNAL_HOOK_SET
        case -0x7ff8fa69:
switchD_14000356c_caseD_80070597:
          return "ERROR_HOOK_NOT_INSTALLED";  // ERROR_HOOK_NOT_INSTALLED
        case -0x7ff8fa68:
switchD_14000356c_caseD_80070598:
          return "ERROR_INVALID_LB_MESSAGE";  // ERROR_INVALID_LB_MESSAGE
        case -0x7ff8fa67:
switchD_14000356c_caseD_80070599:
          return "ERROR_SETCOUNT_ON_BAD_LB";  // ERROR_SETCOUNT_ON_BAD_LB
        case -0x7ff8fa66:
switchD_14000356c_caseD_8007059a:
          return "ERROR_LB_WITHOUT_TABSTOPS";  // ERROR_LB_WITHOUT_TABSTOPS
        case -0x7ff8fa65:
switchD_14000356c_caseD_8007059b:
          return "ERROR_DESTROY_OBJECT_OF_OTHER_THREAD";  // ERROR_DESTROY_OBJECT_OF_OTHER_THREAD
        case -0x7ff8fa64:
switchD_14000356c_caseD_8007059c:
          return "ERROR_CHILD_WINDOW_MENU";  // ERROR_CHILD_WINDOW_MENU
        case -0x7ff8fa63:
switchD_14000356c_caseD_8007059d:
          return "ERROR_NO_SYSTEM_MENU";  // ERROR_NO_SYSTEM_MENU
        case -0x7ff8fa62:
switchD_14000356c_caseD_8007059e:
          return "ERROR_INVALID_MSGBOX_STYLE";  // ERROR_INVALID_MSGBOX_STYLE
        case -0x7ff8fa61:
switchD_14000356c_caseD_8007059f:
          return "ERROR_INVALID_SPI_VALUE";  // ERROR_INVALID_SPI_VALUE
        case -0x7ff8fa60:
switchD_14000356c_caseD_800705a0:
          return "ERROR_SCREEN_ALREADY_LOCKED";  // ERROR_SCREEN_ALREADY_LOCKED
        case -0x7ff8fa5f:
switchD_14000356c_caseD_800705a1:
          return "ERROR_HWNDS_HAVE_DIFF_PARENT";  // ERROR_HWNDS_HAVE_DIFF_PARENT
        case -0x7ff8fa5e:
switchD_14000356c_caseD_800705a2:
          return "ERROR_NOT_CHILD_WINDOW";  // ERROR_NOT_CHILD_WINDOW
        case -0x7ff8fa5d:
switchD_14000356c_caseD_800705a3:
          return "ERROR_INVALID_GW_COMMAND";  // ERROR_INVALID_GW_COMMAND
        case -0x7ff8fa5c:
switchD_14000356c_caseD_800705a4:
          return "ERROR_INVALID_THREAD_ID";  // ERROR_INVALID_THREAD_ID
        case -0x7ff8fa5b:
switchD_14000356c_caseD_800705a5:
          return "ERROR_NON_MDICHILD_WINDOW";  // ERROR_NON_MDICHILD_WINDOW
        case -0x7ff8fa5a:
switchD_14000356c_caseD_800705a6:
          return "ERROR_POPUP_ALREADY_ACTIVE";  // ERROR_POPUP_ALREADY_ACTIVE
        case -0x7ff8fa59:
switchD_14000356c_caseD_800705a7:
          return "ERROR_NO_SCROLLBARS";  // ERROR_NO_SCROLLBARS
        case -0x7ff8fa58:
switchD_14000356c_caseD_800705a8:
          return "ERROR_INVALID_SCROLLBAR_RANGE";  // ERROR_INVALID_SCROLLBAR_RANGE
        case -0x7ff8fa57:
switchD_14000356c_caseD_800705a9:
          return "ERROR_INVALID_SHOWWIN_COMMAND";  // ERROR_INVALID_SHOWWIN_COMMAND
        case -0x7ff8fa56:
switchD_14000356c_caseD_800705aa:
          return "ERROR_NO_SYSTEM_RESOURCES";  // ERROR_NO_SYSTEM_RESOURCES
        case -0x7ff8fa55:
switchD_14000356c_caseD_800705ab:
          return "ERROR_NONPAGED_SYSTEM_RESOURCES";  // ERROR_NONPAGED_SYSTEM_RESOURCES
        case -0x7ff8fa54:
switchD_14000356c_caseD_800705ac:
          return "ERROR_PAGED_SYSTEM_RESOURCES";  // ERROR_PAGED_SYSTEM_RESOURCES
        case -0x7ff8fa53:
switchD_14000356c_caseD_800705ad:
          return "ERROR_WORKING_SET_QUOTA";  // ERROR_WORKING_SET_QUOTA
        case -0x7ff8fa52:
switchD_14000356c_caseD_800705ae:
          return "ERROR_PAGEFILE_QUOTA";  // ERROR_PAGEFILE_QUOTA
        case -0x7ff8fa51:
switchD_14000356c_caseD_800705af:
          return "ERROR_COMMITMENT_LIMIT";  // ERROR_COMMITMENT_LIMIT
        case -0x7ff8fa50:
switchD_14000356c_caseD_800705b0:
          return "ERROR_MENU_ITEM_NOT_FOUND";  // ERROR_MENU_ITEM_NOT_FOUND
        case -0x7ff8fa4f:
switchD_14000356c_caseD_800705b1:
          return "ERROR_INVALID_KEYBOARD_HANDLE";  // ERROR_INVALID_KEYBOARD_HANDLE
        case -0x7ff8fa4e:
switchD_14000356c_caseD_800705b2:
          return "ERROR_HOOK_TYPE_NOT_ALLOWED";  // ERROR_HOOK_TYPE_NOT_ALLOWED
        case -0x7ff8fa4d:
switchD_14000356c_caseD_800705b3:
          return "ERROR_REQUIRES_INTERACTIVE_WINDOWSTATION";  // ERROR_REQUIRES_INTERACTIVE_WINDOWSTATION
        case -0x7ff8fa4c:
switchD_14000356c_caseD_800705b4:
          return "ERROR_TIMEOUT";  // ERROR_TIMEOUT
        case -0x7ff8fa4b:
switchD_14000356c_caseD_800705b5:
          return "ERROR_INVALID_MONITOR_HANDLE";  // ERROR_INVALID_MONITOR_HANDLE
        case -0x7ff8fa24:
          goto switchD_14000356c_caseD_800705dc;
        case -0x7ff8fa23:
switchD_14000356c_caseD_800705dd:
          return "ERROR_EVENTLOG_CANT_START";  // ERROR_EVENTLOG_CANT_START
        case -0x7ff8fa22:
switchD_14000356c_caseD_800705de:
          return "ERROR_LOG_FILE_FULL";  // ERROR_LOG_FILE_FULL
        case -0x7ff8fa21:
switchD_14000356c_caseD_800705df:
          return "ERROR_EVENTLOG_FILE_CHANGED";  // ERROR_EVENTLOG_FILE_CHANGED
        case -0x7ff8f9bf:
switchD_14000356c_caseD_80070641:
          return "ERROR_INSTALL_SERVICE_FAILURE";  // ERROR_INSTALL_SERVICE_FAILURE
        case -0x7ff8f9be:
switchD_14000356c_caseD_80070642:
          return "ERROR_INSTALL_USEREXIT";  // ERROR_INSTALL_USEREXIT
        case -0x7ff8f9bd:
switchD_14000356c_caseD_80070643:
          return "ERROR_INSTALL_FAILURE";  // ERROR_INSTALL_FAILURE
        case -0x7ff8f9bc:
switchD_14000356c_caseD_80070644:
          return "ERROR_INSTALL_SUSPEND";  // ERROR_INSTALL_SUSPEND
        case -0x7ff8f9bb:
switchD_14000356c_caseD_80070645:
          return "ERROR_UNKNOWN_PRODUCT";  // ERROR_UNKNOWN_PRODUCT
        case -0x7ff8f9ba:
switchD_14000356c_caseD_80070646:
          return "ERROR_UNKNOWN_FEATURE";  // ERROR_UNKNOWN_FEATURE
        case -0x7ff8f9b9:
switchD_14000356c_caseD_80070647:
          return "ERROR_UNKNOWN_COMPONENT";  // ERROR_UNKNOWN_COMPONENT
        case -0x7ff8f9b8:
switchD_14000356c_caseD_80070648:
          return "ERROR_UNKNOWN_PROPERTY";  // ERROR_UNKNOWN_PROPERTY
        case -0x7ff8f9b7:
switchD_14000356c_caseD_80070649:
          return "ERROR_INVALID_HANDLE_STATE";  // ERROR_INVALID_HANDLE_STATE
        case -0x7ff8f9b6:
switchD_14000356c_caseD_8007064a:
          return "ERROR_BAD_CONFIGURATION";  // ERROR_BAD_CONFIGURATION
        case -0x7ff8f9b5:
switchD_14000356c_caseD_8007064b:
          return "ERROR_INDEX_ABSENT";  // ERROR_INDEX_ABSENT
        case -0x7ff8f9b4:
switchD_14000356c_caseD_8007064c:
          return "ERROR_INSTALL_SOURCE_ABSENT";  // ERROR_INSTALL_SOURCE_ABSENT
        case -0x7ff8f9b3:
switchD_14000356c_caseD_8007064d:
          return "ERROR_INSTALL_PACKAGE_VERSION";  // ERROR_INSTALL_PACKAGE_VERSION
        case -0x7ff8f9b2:
switchD_14000356c_caseD_8007064e:
          return "ERROR_PRODUCT_UNINSTALLED";  // ERROR_PRODUCT_UNINSTALLED
        case -0x7ff8f9b1:
switchD_14000356c_caseD_8007064f:
          return "ERROR_BAD_QUERY_SYNTAX";  // ERROR_BAD_QUERY_SYNTAX
        case -0x7ff8f9b0:
switchD_14000356c_caseD_80070650:
          return "ERROR_INVALID_FIELD";  // ERROR_INVALID_FIELD
        case -0x7ff8f9af:
switchD_14000356c_caseD_80070651:
          return "ERROR_DEVICE_REMOVED";  // ERROR_DEVICE_REMOVED
        case -0x7ff8f9ae:
switchD_14000356c_caseD_80070652:
          return "ERROR_INSTALL_ALREADY_RUNNING";  // ERROR_INSTALL_ALREADY_RUNNING
        case -0x7ff8f9ad:
switchD_14000356c_caseD_80070653:
          return "ERROR_INSTALL_PACKAGE_OPEN_FAILED";  // ERROR_INSTALL_PACKAGE_OPEN_FAILED
        case -0x7ff8f9ac:
switchD_14000356c_caseD_80070654:
          return "ERROR_INSTALL_PACKAGE_INVALID";  // ERROR_INSTALL_PACKAGE_INVALID
        case -0x7ff8f9ab:
switchD_14000356c_caseD_80070655:
          return "ERROR_INSTALL_UI_FAILURE";  // ERROR_INSTALL_UI_FAILURE
        case -0x7ff8f9aa:
switchD_14000356c_caseD_80070656:
          return "ERROR_INSTALL_LOG_FAILURE";  // ERROR_INSTALL_LOG_FAILURE
        case -0x7ff8f9a9:
switchD_14000356c_caseD_80070657:
          return "ERROR_INSTALL_LANGUAGE_UNSUPPORTED";  // ERROR_INSTALL_LANGUAGE_UNSUPPORTED
        case -0x7ff8f9a8:
switchD_14000356c_caseD_80070658:
          return "ERROR_INSTALL_TRANSFORM_FAILURE";  // ERROR_INSTALL_TRANSFORM_FAILURE
        case -0x7ff8f9a7:
switchD_14000356c_caseD_80070659:
          return "ERROR_INSTALL_PACKAGE_REJECTED";  // ERROR_INSTALL_PACKAGE_REJECTED
        case -0x7ff8f9a6:
switchD_14000356c_caseD_8007065a:
          return "ERROR_FUNCTION_NOT_CALLED";  // ERROR_FUNCTION_NOT_CALLED
        case -0x7ff8f9a5:
switchD_14000356c_caseD_8007065b:
          return "ERROR_FUNCTION_FAILED";  // ERROR_FUNCTION_FAILED
        case -0x7ff8f9a4:
switchD_14000356c_caseD_8007065c:
          return "ERROR_INVALID_TABLE";  // ERROR_INVALID_TABLE
        case -0x7ff8f9a3:
switchD_14000356c_caseD_8007065d:
          return "ERROR_DATATYPE_MISMATCH";  // ERROR_DATATYPE_MISMATCH
        case -0x7ff8f9a2:
switchD_14000356c_caseD_8007065e:
          return "ERROR_UNSUPPORTED_TYPE";  // ERROR_UNSUPPORTED_TYPE
        case -0x7ff8f9a1:
switchD_14000356c_caseD_8007065f:
          return "ERROR_CREATE_FAILED";  // ERROR_CREATE_FAILED
        case -0x7ff8f9a0:
switchD_14000356c_caseD_80070660:
          return "ERROR_INSTALL_TEMP_UNWRITABLE";  // ERROR_INSTALL_TEMP_UNWRITABLE
        case -0x7ff8f99f:
switchD_14000356c_caseD_80070661:
          return "ERROR_INSTALL_PLATFORM_UNSUPPORTED";  // ERROR_INSTALL_PLATFORM_UNSUPPORTED
        case -0x7ff8f99e:
switchD_14000356c_caseD_80070662:
          return "ERROR_INSTALL_NOTUSED";  // ERROR_INSTALL_NOTUSED
        case -0x7ff8f99d:
switchD_14000356c_caseD_80070663:
          return "ERROR_PATCH_PACKAGE_OPEN_FAILED";  // ERROR_PATCH_PACKAGE_OPEN_FAILED
        case -0x7ff8f99c:
switchD_14000356c_caseD_80070664:
          return "ERROR_PATCH_PACKAGE_INVALID";  // ERROR_PATCH_PACKAGE_INVALID
        case -0x7ff8f99b:
switchD_14000356c_caseD_80070665:
          return "ERROR_PATCH_PACKAGE_UNSUPPORTED";  // ERROR_PATCH_PACKAGE_UNSUPPORTED
        case -0x7ff8f99a:
switchD_14000356c_caseD_80070666:
          return "ERROR_PRODUCT_VERSION";  // ERROR_PRODUCT_VERSION
        case -0x7ff8f999:
switchD_14000356c_caseD_80070667:
          return "ERROR_INVALID_COMMAND_LINE";  // ERROR_INVALID_COMMAND_LINE
        case -0x7ff8f998:
switchD_14000356c_caseD_80070668:
          return "ERROR_INSTALL_REMOTE_DISALLOWED";  // ERROR_INSTALL_REMOTE_DISALLOWED
        case -0x7ff8f997:
switchD_14000356c_caseD_80070669:
          return "ERROR_SUCCESS_REBOOT_INITIATED";  // ERROR_SUCCESS_REBOOT_INITIATED
        case -0x7ff8f996:
switchD_14000356c_caseD_8007066a:
          return "ERROR_PATCH_TARGET_NOT_FOUND";  // ERROR_PATCH_TARGET_NOT_FOUND
        case -0x7ff8f995:
switchD_14000356c_caseD_8007066b:
          return "ERROR_PATCH_PACKAGE_REJECTED";  // ERROR_PATCH_PACKAGE_REJECTED
        case -0x7ff8f994:
switchD_14000356c_caseD_8007066c:
          return "ERROR_INSTALL_TRANSFORM_REJECTED";  // ERROR_INSTALL_TRANSFORM_REJECTED
        case -0x7ff8f95c:
switchD_14000356c_caseD_800706a4:
          return "RPC_S_INVALID_STRING_BINDING";  // RPC_S_INVALID_STRING_BINDING
        case -0x7ff8f95b:
switchD_14000356c_caseD_800706a5:
          return "RPC_S_WRONG_KIND_OF_BINDING";  // RPC_S_WRONG_KIND_OF_BINDING
        case -0x7ff8f95a:
switchD_14000356c_caseD_800706a6:
          return "RPC_S_INVALID_BINDING";  // RPC_S_INVALID_BINDING
        case -0x7ff8f959:
switchD_14000356c_caseD_800706a7:
          return "RPC_S_PROTSEQ_NOT_SUPPORTED";  // RPC_S_PROTSEQ_NOT_SUPPORTED
        case -0x7ff8f958:
switchD_14000356c_caseD_800706a8:
          return "RPC_S_INVALID_RPC_PROTSEQ";  // RPC_S_INVALID_RPC_PROTSEQ
        case -0x7ff8f957:
switchD_14000356c_caseD_800706a9:
          return "RPC_S_INVALID_STRING_UUID";  // RPC_S_INVALID_STRING_UUID
        case -0x7ff8f956:
switchD_14000356c_caseD_800706aa:
          return "RPC_S_INVALID_ENDPOINT_FORMAT";  // RPC_S_INVALID_ENDPOINT_FORMAT
        case -0x7ff8f955:
switchD_14000356c_caseD_800706ab:
          return "RPC_S_INVALID_NET_ADDR";  // RPC_S_INVALID_NET_ADDR
        case -0x7ff8f954:
switchD_14000356c_caseD_800706ac:
          return "RPC_S_NO_ENDPOINT_FOUND";  // RPC_S_NO_ENDPOINT_FOUND
        case -0x7ff8f953:
switchD_14000356c_caseD_800706ad:
          return "RPC_S_INVALID_TIMEOUT";  // RPC_S_INVALID_TIMEOUT
        case -0x7ff8f952:
switchD_14000356c_caseD_800706ae:
          return "RPC_S_OBJECT_NOT_FOUND";  // RPC_S_OBJECT_NOT_FOUND
        case -0x7ff8f951:
switchD_14000356c_caseD_800706af:
          return "RPC_S_ALREADY_REGISTERED";  // RPC_S_ALREADY_REGISTERED
        case -0x7ff8f950:
switchD_14000356c_caseD_800706b0:
          return "RPC_S_TYPE_ALREADY_REGISTERED";  // RPC_S_TYPE_ALREADY_REGISTERED
        case -0x7ff8f94f:
switchD_14000356c_caseD_800706b1:
          return "RPC_S_ALREADY_LISTENING";  // RPC_S_ALREADY_LISTENING
        case -0x7ff8f94e:
switchD_14000356c_caseD_800706b2:
          return "RPC_S_NO_PROTSEQS_REGISTERED";  // RPC_S_NO_PROTSEQS_REGISTERED
        case -0x7ff8f94d:
switchD_14000356c_caseD_800706b3:
          return "RPC_S_NOT_LISTENING";  // RPC_S_NOT_LISTENING
        case -0x7ff8f94c:
switchD_14000356c_caseD_800706b4:
          return "RPC_S_UNKNOWN_MGR_TYPE";  // RPC_S_UNKNOWN_MGR_TYPE
        case -0x7ff8f94b:
switchD_14000356c_caseD_800706b5:
          return "RPC_S_UNKNOWN_IF";  // RPC_S_UNKNOWN_IF
        case -0x7ff8f94a:
switchD_14000356c_caseD_800706b6:
          return "RPC_S_NO_BINDINGS";  // RPC_S_NO_BINDINGS
        case -0x7ff8f949:
switchD_14000356c_caseD_800706b7:
          return "RPC_S_NO_PROTSEQS";  // RPC_S_NO_PROTSEQS
        case -0x7ff8f948:
switchD_14000356c_caseD_800706b8:
          return "RPC_S_CANT_CREATE_ENDPOINT";  // RPC_S_CANT_CREATE_ENDPOINT
        case -0x7ff8f947:
switchD_14000356c_caseD_800706b9:
          return "RPC_S_OUT_OF_RESOURCES";  // RPC_S_OUT_OF_RESOURCES
        case -0x7ff8f946:
switchD_14000356c_caseD_800706ba:
          return "RPC_S_SERVER_UNAVAILABLE";  // RPC_S_SERVER_UNAVAILABLE
        case -0x7ff8f945:
switchD_14000356c_caseD_800706bb:
          return "RPC_S_SERVER_TOO_BUSY";  // RPC_S_SERVER_TOO_BUSY
        case -0x7ff8f944:
switchD_14000356c_caseD_800706bc:
          return "RPC_S_INVALID_NETWORK_OPTIONS";  // RPC_S_INVALID_NETWORK_OPTIONS
        case -0x7ff8f943:
switchD_14000356c_caseD_800706bd:
          return "RPC_S_NO_CALL_ACTIVE";  // RPC_S_NO_CALL_ACTIVE
        case -0x7ff8f942:
switchD_14000356c_caseD_800706be:
          return "RPC_S_CALL_FAILED";  // RPC_S_CALL_FAILED
        case -0x7ff8f941:
switchD_14000356c_caseD_800706bf:
          return "RPC_S_CALL_FAILED_DNE";  // RPC_S_CALL_FAILED_DNE
        case -0x7ff8f940:
switchD_14000356c_caseD_800706c0:
          return "RPC_S_PROTOCOL_ERROR";  // RPC_S_PROTOCOL_ERROR
        case -0x7ff8f93e:
switchD_14000356c_caseD_800706c2:
          return "RPC_S_UNSUPPORTED_TRANS_SYN";  // RPC_S_UNSUPPORTED_TRANS_SYN
        case -0x7ff8f93c:
switchD_14000356c_caseD_800706c4:
          return "RPC_S_UNSUPPORTED_TYPE";  // RPC_S_UNSUPPORTED_TYPE
        case -0x7ff8f93b:
switchD_14000356c_caseD_800706c5:
          return "RPC_S_INVALID_TAG";  // RPC_S_INVALID_TAG
        }
      }
    }
    else if (error_code < -0x7ff8f765) {
      if (error_code == -0x7ff8f766) {
LAB_140009ee4:
        return "ERROR_BAD_USERNAME";  // ERROR_BAD_USERNAME
      }
      if (error_code + 0x7ff8f939U < 0x177) {
        switch(rpc_switch[(int)(error_code + 0x7ff8f939U)]) {
        case 0:
switchD_1400035ab_caseD_0:
          return "RPC_S_NO_ENTRY_NAME";  // RPC_S_NO_ENTRY_NAME
        case 1:
switchD_1400035ab_caseD_1:
          return "RPC_S_INVALID_NAME_SYNTAX";  // RPC_S_INVALID_NAME_SYNTAX
        case 2:
switchD_1400035ab_caseD_2:
          return "RPC_S_UNSUPPORTED_NAME_SYNTAX";  // RPC_S_UNSUPPORTED_NAME_SYNTAX
        case 3:
switchD_1400035ab_caseD_3:
          return "RPC_S_UUID_NO_ADDRESS";  // RPC_S_UUID_NO_ADDRESS
        case 4:
switchD_1400035ab_caseD_4:
          return "RPC_S_DUPLICATE_ENDPOINT";  // RPC_S_DUPLICATE_ENDPOINT
        case 5:
switchD_1400035ab_caseD_5:
          return "RPC_S_UNKNOWN_AUTHN_TYPE";  // RPC_S_UNKNOWN_AUTHN_TYPE
        case 6:
switchD_1400035ab_caseD_6:
          return "RPC_S_MAX_CALLS_TOO_SMALL";  // RPC_S_MAX_CALLS_TOO_SMALL
        case 7:
switchD_1400035ab_caseD_7:
          return "RPC_S_STRING_TOO_LONG";  // RPC_S_STRING_TOO_LONG
        case 8:
switchD_1400035ab_caseD_8:
          return "RPC_S_PROTSEQ_NOT_FOUND";  // RPC_S_PROTSEQ_NOT_FOUND
        case 9:
switchD_1400035ab_caseD_9:
          return "RPC_S_PROCNUM_OUT_OF_RANGE";  // RPC_S_PROCNUM_OUT_OF_RANGE
        case 10:
switchD_1400035ab_caseD_a:
          return "RPC_S_BINDING_HAS_NO_AUTH";  // RPC_S_BINDING_HAS_NO_AUTH
        case 0xb:
switchD_1400035ab_caseD_b:
          return "RPC_S_UNKNOWN_AUTHN_SERVICE";  // RPC_S_UNKNOWN_AUTHN_SERVICE
        case 0xc:
switchD_1400035ab_caseD_c:
          return "RPC_S_UNKNOWN_AUTHN_LEVEL";  // RPC_S_UNKNOWN_AUTHN_LEVEL
        case 0xd:
switchD_1400035ab_caseD_d:
          return "RPC_S_INVALID_AUTH_IDENTITY";  // RPC_S_INVALID_AUTH_IDENTITY
        case 0xe:
switchD_1400035ab_caseD_e:
          return "RPC_S_UNKNOWN_AUTHZ_SERVICE";  // RPC_S_UNKNOWN_AUTHZ_SERVICE
        case 0xf:
switchD_1400035ab_caseD_f:
          return "EPT_S_INVALID_ENTRY";  // EPT_S_INVALID_ENTRY
        case 0x10:
switchD_1400035ab_caseD_10:
          return "EPT_S_CANT_PERFORM_OP";  // EPT_S_CANT_PERFORM_OP
        case 0x11:
switchD_1400035ab_caseD_11:
          return "EPT_S_NOT_REGISTERED";  // EPT_S_NOT_REGISTERED
        case 0x12:
switchD_1400035ab_caseD_12:
          return "RPC_S_NOTHING_TO_EXPORT";  // RPC_S_NOTHING_TO_EXPORT
        case 0x13:
switchD_1400035ab_caseD_13:
          return "RPC_S_INCOMPLETE_NAME";  // RPC_S_INCOMPLETE_NAME
        case 0x14:
switchD_1400035ab_caseD_14:
          return "RPC_S_INVALID_VERS_OPTION";  // RPC_S_INVALID_VERS_OPTION
        case 0x15:
switchD_1400035ab_caseD_15:
          return "RPC_S_NO_MORE_MEMBERS";  // RPC_S_NO_MORE_MEMBERS
        case 0x16:
switchD_1400035ab_caseD_16:
          return "RPC_S_NOT_ALL_OBJS_UNEXPORTED";  // RPC_S_NOT_ALL_OBJS_UNEXPORTED
        case 0x17:
switchD_1400035ab_caseD_17:
          return "RPC_S_INTERFACE_NOT_FOUND";  // RPC_S_INTERFACE_NOT_FOUND
        case 0x18:
switchD_1400035ab_caseD_18:
          return "RPC_S_ENTRY_ALREADY_EXISTS";  // RPC_S_ENTRY_ALREADY_EXISTS
        case 0x19:
switchD_1400035ab_caseD_19:
          return "RPC_S_ENTRY_NOT_FOUND";  // RPC_S_ENTRY_NOT_FOUND
        case 0x1a:
switchD_1400035ab_caseD_1a:
          return "RPC_S_NAME_SERVICE_UNAVAILABLE";  // RPC_S_NAME_SERVICE_UNAVAILABLE
        case 0x1b:
switchD_1400035ab_caseD_1b:
          return "RPC_S_INVALID_NAF_ID";  // RPC_S_INVALID_NAF_ID
        case 0x1c:
switchD_1400035ab_caseD_1c:
          return "RPC_S_CANNOT_SUPPORT";  // RPC_S_CANNOT_SUPPORT
        case 0x1d:
switchD_1400035ab_caseD_1d:
          return "RPC_S_NO_CONTEXT_AVAILABLE";  // RPC_S_NO_CONTEXT_AVAILABLE
        case 0x1e:
switchD_1400035ab_caseD_1e:
          return "RPC_S_INTERNAL_ERROR";  // RPC_S_INTERNAL_ERROR
        case 0x1f:
switchD_1400035ab_caseD_1f:
          return "RPC_S_ZERO_DIVIDE";  // RPC_S_ZERO_DIVIDE
        case 0x20:
switchD_1400035ab_caseD_20:
          return "RPC_S_ADDRESS_ERROR";  // RPC_S_ADDRESS_ERROR
        case 0x21:
switchD_1400035ab_caseD_21:
          return "RPC_S_FP_DIV_ZERO";  // RPC_S_FP_DIV_ZERO
        case 0x22:
switchD_1400035ab_caseD_22:
          return "RPC_S_FP_UNDERFLOW";  // RPC_S_FP_UNDERFLOW
        case 0x23:
switchD_1400035ab_caseD_23:
          return "RPC_S_FP_OVERFLOW";  // RPC_S_FP_OVERFLOW
        case 0x24:
switchD_1400035ab_caseD_24:
          return "RPC_X_NO_MORE_ENTRIES";  // RPC_X_NO_MORE_ENTRIES
        case 0x25:
switchD_1400035ab_caseD_25:
          return "RPC_X_SS_CHAR_TRANS_OPEN_FAIL";  // RPC_X_SS_CHAR_TRANS_OPEN_FAIL
        case 0x26:
switchD_1400035ab_caseD_26:
          return "RPC_X_SS_CHAR_TRANS_SHORT_FILE";  // RPC_X_SS_CHAR_TRANS_SHORT_FILE
        case 0x27:
switchD_1400035ab_caseD_27:
          return "RPC_X_SS_IN_NULL_CONTEXT";  // RPC_X_SS_IN_NULL_CONTEXT
        case 0x28:
switchD_1400035ab_caseD_28:
          return "RPC_X_SS_CONTEXT_DAMAGED";  // RPC_X_SS_CONTEXT_DAMAGED
        case 0x29:
switchD_1400035ab_caseD_29:
          return "RPC_X_SS_HANDLES_MISMATCH";  // RPC_X_SS_HANDLES_MISMATCH
        case 0x2a:
switchD_1400035ab_caseD_2a:
          return "RPC_X_SS_CANNOT_GET_CALL_HANDLE";  // RPC_X_SS_CANNOT_GET_CALL_HANDLE
        case 0x2b:
switchD_1400035ab_caseD_2b:
          return "RPC_X_NULL_REF_POINTER";  // RPC_X_NULL_REF_POINTER
        case 0x2c:
switchD_1400035ab_caseD_2c:
          return "RPC_X_ENUM_VALUE_OUT_OF_RANGE";  // RPC_X_ENUM_VALUE_OUT_OF_RANGE
        case 0x2d:
switchD_1400035ab_caseD_2d:
          return "RPC_X_BYTE_COUNT_TOO_SMALL";  // RPC_X_BYTE_COUNT_TOO_SMALL
        case 0x2e:
switchD_1400035ab_caseD_2e:
          return "RPC_X_BAD_STUB_DATA";  // RPC_X_BAD_STUB_DATA
        case 0x2f:
switchD_1400035ab_caseD_2f:
          return "ERROR_INVALID_USER_BUFFER";  // ERROR_INVALID_USER_BUFFER
        case 0x30:
switchD_1400035ab_caseD_30:
          return "ERROR_UNRECOGNIZED_MEDIA";  // ERROR_UNRECOGNIZED_MEDIA
        case 0x31:
switchD_1400035ab_caseD_31:
          return "ERROR_NO_TRUST_LSA_SECRET";  // ERROR_NO_TRUST_LSA_SECRET
        case 0x32:
switchD_1400035ab_caseD_32:
          return "ERROR_NO_TRUST_SAM_ACCOUNT";  // ERROR_NO_TRUST_SAM_ACCOUNT
        case 0x33:
switchD_1400035ab_caseD_33:
          return "ERROR_TRUSTED_DOMAIN_FAILURE";  // ERROR_TRUSTED_DOMAIN_FAILURE
        case 0x34:
switchD_1400035ab_caseD_34:
          return "ERROR_TRUSTED_RELATIONSHIP_FAILURE";  // ERROR_TRUSTED_RELATIONSHIP_FAILURE
        case 0x35:
switchD_1400035ab_caseD_35:
          return "ERROR_TRUST_FAILURE";  // ERROR_TRUST_FAILURE
        case 0x36:
switchD_1400035ab_caseD_36:
          return "RPC_S_CALL_IN_PROGRESS";  // RPC_S_CALL_IN_PROGRESS
        case 0x37:
switchD_1400035ab_caseD_37:
          return "ERROR_NETLOGON_NOT_STARTED";  // ERROR_NETLOGON_NOT_STARTED
        case 0x38:
switchD_1400035ab_caseD_38:
          return "ERROR_ACCOUNT_EXPIRED";  // ERROR_ACCOUNT_EXPIRED
        case 0x39:
switchD_1400035ab_caseD_39:
          return "ERROR_REDIRECTOR_HAS_OPEN_HANDLES";  // ERROR_REDIRECTOR_HAS_OPEN_HANDLES
        case 0x3a:
switchD_1400035ab_caseD_3a:
          return "ERROR_PRINTER_DRIVER_ALREADY_INSTALLED";  // ERROR_PRINTER_DRIVER_ALREADY_INSTALLED
        case 0x3b:
switchD_1400035ab_caseD_3b:
          return "ERROR_UNKNOWN_PORT";  // ERROR_UNKNOWN_PORT
        case 0x3c:
switchD_1400035ab_caseD_3c:
          return "ERROR_UNKNOWN_PRINTER_DRIVER";  // ERROR_UNKNOWN_PRINTER_DRIVER
        case 0x3d:
switchD_1400035ab_caseD_3d:
          return "ERROR_UNKNOWN_PRINTPROCESSOR";  // ERROR_UNKNOWN_PRINTPROCESSOR
        case 0x3e:
switchD_1400035ab_caseD_3e:
          return "ERROR_INVALID_SEPARATOR_FILE";  // ERROR_INVALID_SEPARATOR_FILE
        case 0x3f:
switchD_1400035ab_caseD_3f:
          return "ERROR_INVALID_PRIORITY";  // ERROR_INVALID_PRIORITY
        case 0x40:
switchD_1400035ab_caseD_40:
          return "ERROR_INVALID_PRINTER_NAME";  // ERROR_INVALID_PRINTER_NAME
        case 0x41:
switchD_1400035ab_caseD_41:
          return "ERROR_PRINTER_ALREADY_EXISTS";  // ERROR_PRINTER_ALREADY_EXISTS
        case 0x42:
switchD_1400035ab_caseD_42:
          return "ERROR_INVALID_PRINTER_COMMAND";  // ERROR_INVALID_PRINTER_COMMAND
        case 0x43:
switchD_1400035ab_caseD_43:
          return "ERROR_INVALID_DATATYPE";  // ERROR_INVALID_DATATYPE
        case 0x44:
switchD_1400035ab_caseD_44:
          return "ERROR_INVALID_ENVIRONMENT";  // ERROR_INVALID_ENVIRONMENT
        case 0x45:
switchD_1400035ab_caseD_45:
          return "RPC_S_NO_MORE_BINDINGS";  // RPC_S_NO_MORE_BINDINGS
        case 0x46:
switchD_1400035ab_caseD_46:
          return "ERROR_NOLOGON_INTERDOMAIN_TRUST_ACCOUNT";  // ERROR_NOLOGON_INTERDOMAIN_TRUST_ACCOUNT
        case 0x47:
switchD_1400035ab_caseD_47:
          return "ERROR_NOLOGON_WORKSTATION_TRUST_ACCOUNT";  // ERROR_NOLOGON_WORKSTATION_TRUST_ACCOUNT
        case 0x48:
switchD_1400035ab_caseD_48:
          return "ERROR_NOLOGON_SERVER_TRUST_ACCOUNT";  // ERROR_NOLOGON_SERVER_TRUST_ACCOUNT
        case 0x49:
switchD_1400035ab_caseD_49:
          return "ERROR_DOMAIN_TRUST_INCONSISTENT";  // ERROR_DOMAIN_TRUST_INCONSISTENT
        case 0x4a:
switchD_1400035ab_caseD_4a:
          return "ERROR_SERVER_HAS_OPEN_HANDLES";  // ERROR_SERVER_HAS_OPEN_HANDLES
        case 0x4b:
switchD_1400035ab_caseD_4b:
          return "ERROR_RESOURCE_DATA_NOT_FOUND";  // ERROR_RESOURCE_DATA_NOT_FOUND
        case 0x4c:
switchD_1400035ab_caseD_4c:
          return "ERROR_RESOURCE_TYPE_NOT_FOUND";  // ERROR_RESOURCE_TYPE_NOT_FOUND
        case 0x4d:
switchD_1400035ab_caseD_4d:
          return "ERROR_RESOURCE_NAME_NOT_FOUND";  // ERROR_RESOURCE_NAME_NOT_FOUND
        case 0x4e:
switchD_1400035ab_caseD_4e:
          return "ERROR_RESOURCE_LANG_NOT_FOUND";  // ERROR_RESOURCE_LANG_NOT_FOUND
        case 0x4f:
switchD_1400035ab_caseD_4f:
          return "ERROR_NOT_ENOUGH_QUOTA";  // ERROR_NOT_ENOUGH_QUOTA
        case 0x50:
switchD_1400035ab_caseD_50:
          return "RPC_S_NO_INTERFACES";  // RPC_S_NO_INTERFACES
        case 0x51:
switchD_1400035ab_caseD_51:
          return "RPC_S_CALL_CANCELLED";  // RPC_S_CALL_CANCELLED
        case 0x52:
switchD_1400035ab_caseD_52:
          return "RPC_S_BINDING_INCOMPLETE";  // RPC_S_BINDING_INCOMPLETE
        case 0x53:
switchD_1400035ab_caseD_53:
          return "RPC_S_COMM_FAILURE";  // RPC_S_COMM_FAILURE
        case 0x54:
switchD_1400035ab_caseD_54:
          return "RPC_S_UNSUPPORTED_AUTHN_LEVEL";  // RPC_S_UNSUPPORTED_AUTHN_LEVEL
        case 0x55:
switchD_1400035ab_caseD_55:
          return "RPC_S_NO_PRINC_NAME";  // RPC_S_NO_PRINC_NAME
        case 0x56:
switchD_1400035ab_caseD_56:
          return "RPC_S_NOT_RPC_ERROR";  // RPC_S_NOT_RPC_ERROR
        case 0x57:
switchD_1400035ab_caseD_57:
          return "RPC_S_UUID_LOCAL_ONLY";  // RPC_S_UUID_LOCAL_ONLY
        case 0x58:
switchD_1400035ab_caseD_58:
          return "RPC_S_SEC_PKG_ERROR";  // RPC_S_SEC_PKG_ERROR
        case 0x59:
switchD_1400035ab_caseD_59:
          return "RPC_S_NOT_CANCELLED";  // RPC_S_NOT_CANCELLED
        case 0x5a:
switchD_1400035ab_caseD_5a:
          return "RPC_X_INVALID_ES_ACTION";  // RPC_X_INVALID_ES_ACTION
        case 0x5b:
switchD_1400035ab_caseD_5b:
          return "RPC_X_WRONG_ES_VERSION";  // RPC_X_WRONG_ES_VERSION
        case 0x5c:
switchD_1400035ab_caseD_5c:
          return "RPC_X_WRONG_STUB_VERSION";  // RPC_X_WRONG_STUB_VERSION
        case 0x5d:
switchD_1400035ab_caseD_5d:
          return "RPC_X_INVALID_PIPE_OBJECT";  // RPC_X_INVALID_PIPE_OBJECT
        case 0x5e:
switchD_1400035ab_caseD_5e:
          return "RPC_X_WRONG_PIPE_ORDER";  // RPC_X_WRONG_PIPE_ORDER
        case 0x5f:
switchD_1400035ab_caseD_5f:
          return "RPC_X_WRONG_PIPE_VERSION";  // RPC_X_WRONG_PIPE_VERSION
        case 0x60:
switchD_1400035ab_caseD_60:
          return "RPC_S_GROUP_MEMBER_NOT_FOUND";  // RPC_S_GROUP_MEMBER_NOT_FOUND
        case 0x61:
switchD_1400035ab_caseD_61:
          return "EPT_S_CANT_CREATE";  // EPT_S_CANT_CREATE
        case 0x62:
switchD_1400035ab_caseD_62:
          return "RPC_S_INVALID_OBJECT";  // RPC_S_INVALID_OBJECT
        case 99:
switchD_1400035ab_caseD_63:
          return "ERROR_INVALID_TIME";  // ERROR_INVALID_TIME
        case 100:
switchD_1400035ab_caseD_64:
          return "ERROR_INVALID_FORM_NAME";  // ERROR_INVALID_FORM_NAME
        case 0x65:
switchD_1400035ab_caseD_65:
          return "ERROR_INVALID_FORM_SIZE";  // ERROR_INVALID_FORM_SIZE
        case 0x66:
switchD_1400035ab_caseD_66:
          return "ERROR_ALREADY_WAITING";  // ERROR_ALREADY_WAITING
        case 0x67:
switchD_1400035ab_caseD_67:
          return "ERROR_PRINTER_DELETED";  // ERROR_PRINTER_DELETED
        case 0x68:
switchD_1400035ab_caseD_68:
          return "ERROR_INVALID_PRINTER_STATE";  // ERROR_INVALID_PRINTER_STATE
        case 0x69:
switchD_1400035ab_caseD_69:
          return "ERROR_PASSWORD_MUST_CHANGE";  // ERROR_PASSWORD_MUST_CHANGE
        case 0x6a:
switchD_1400035ab_caseD_6a:
          return "ERROR_DOMAIN_CONTROLLER_NOT_FOUND";  // ERROR_DOMAIN_CONTROLLER_NOT_FOUND
        case 0x6b:
switchD_1400035ab_caseD_6b:
          return "ERROR_ACCOUNT_LOCKED_OUT";  // ERROR_ACCOUNT_LOCKED_OUT
        case 0x6c:
switchD_1400035ab_caseD_6c:
          return "OR_INVALID_OXID";  // OR_INVALID_OXID
        case 0x6d:
switchD_1400035ab_caseD_6d:
          return "OR_INVALID_OID";  // OR_INVALID_OID
        case 0x6e:
switchD_1400035ab_caseD_6e:
          return "OR_INVALID_SET";  // OR_INVALID_SET
        case 0x6f:
switchD_1400035ab_caseD_6f:
          return "RPC_S_SEND_INCOMPLETE";  // RPC_S_SEND_INCOMPLETE
        case 0x70:
switchD_1400035ab_caseD_70:
          return "RPC_S_INVALID_ASYNC_HANDLE";  // RPC_S_INVALID_ASYNC_HANDLE
        case 0x71:
switchD_1400035ab_caseD_71:
          return "RPC_S_INVALID_ASYNC_CALL";  // RPC_S_INVALID_ASYNC_CALL
        case 0x72:
switchD_1400035ab_caseD_72:
          return "RPC_X_PIPE_CLOSED";  // RPC_X_PIPE_CLOSED
        case 0x73:
switchD_1400035ab_caseD_73:
          return "RPC_X_PIPE_DISCIPLINE_ERROR";  // RPC_X_PIPE_DISCIPLINE_ERROR
        case 0x74:
switchD_1400035ab_caseD_74:
          return "RPC_X_PIPE_EMPTY";  // RPC_X_PIPE_EMPTY
        case 0x75:
switchD_1400035ab_caseD_75:
          return "ERROR_NO_SITENAME";  // ERROR_NO_SITENAME
        case 0x76:
switchD_1400035ab_caseD_76:
          return "ERROR_CANT_ACCESS_FILE";  // ERROR_CANT_ACCESS_FILE
        case 0x77:
switchD_1400035ab_caseD_77:
          return "ERROR_CANT_RESOLVE_FILENAME";  // ERROR_CANT_RESOLVE_FILENAME
        case 0x78:
switchD_1400035ab_caseD_78:
          return "RPC_S_ENTRY_TYPE_MISMATCH";  // RPC_S_ENTRY_TYPE_MISMATCH
        case 0x79:
switchD_1400035ab_caseD_79:
          return "RPC_S_NOT_ALL_OBJS_EXPORTED";  // RPC_S_NOT_ALL_OBJS_EXPORTED
        case 0x7a:
switchD_1400035ab_caseD_7a:
          return "RPC_S_INTERFACE_NOT_EXPORTED";  // RPC_S_INTERFACE_NOT_EXPORTED
        case 0x7b:
switchD_1400035ab_caseD_7b:
          return "RPC_S_PROFILE_NOT_ADDED";  // RPC_S_PROFILE_NOT_ADDED
        case 0x7c:
switchD_1400035ab_caseD_7c:
          return "RPC_S_PRF_ELT_NOT_ADDED";  // RPC_S_PRF_ELT_NOT_ADDED
        case 0x7d:
switchD_1400035ab_caseD_7d:
          return "RPC_S_PRF_ELT_NOT_REMOVED";  // RPC_S_PRF_ELT_NOT_REMOVED
        case 0x7e:
switchD_1400035ab_caseD_7e:
          return "RPC_S_GRP_ELT_NOT_ADDED";  // RPC_S_GRP_ELT_NOT_ADDED
        case 0x7f:
switchD_1400035ab_caseD_7f:
          return "RPC_S_GRP_ELT_NOT_REMOVED";  // RPC_S_GRP_ELT_NOT_REMOVED
        case 0x80:
switchD_1400035ab_caseD_80:
          return "ERROR_KM_DRIVER_BLOCKED";  // ERROR_KM_DRIVER_BLOCKED
        case 0x81:
switchD_1400035ab_caseD_81:
          return "ERROR_CONTEXT_EXPIRED";  // ERROR_CONTEXT_EXPIRED
        case 0x82:
switchD_1400035ab_caseD_82:
          return "ERROR_INVALID_PIXEL_FORMAT";  // ERROR_INVALID_PIXEL_FORMAT
        case 0x83:
switchD_1400035ab_caseD_83:
          return "ERROR_BAD_DRIVER";  // ERROR_BAD_DRIVER
        case 0x84:
switchD_1400035ab_caseD_84:
          return "ERROR_INVALID_WINDOW_STYLE";  // ERROR_INVALID_WINDOW_STYLE
        case 0x85:
switchD_1400035ab_caseD_85:
          return "ERROR_METAFILE_NOT_SUPPORTED";  // ERROR_METAFILE_NOT_SUPPORTED
        case 0x86:
switchD_1400035ab_caseD_86:
          return "ERROR_TRANSFORM_NOT_SUPPORTED";  // ERROR_TRANSFORM_NOT_SUPPORTED
        case 0x87:
switchD_1400035ab_caseD_87:
          return "ERROR_CLIPPING_NOT_SUPPORTED";  // ERROR_CLIPPING_NOT_SUPPORTED
        case 0x88:
switchD_1400035ab_caseD_88:
          return "ERROR_INVALID_CMM";  // ERROR_INVALID_CMM
        case 0x89:
switchD_1400035ab_caseD_89:
          return "ERROR_INVALID_PROFILE";  // ERROR_INVALID_PROFILE
        case 0x8a:
switchD_1400035ab_caseD_8a:
          return "ERROR_TAG_NOT_FOUND";  // ERROR_TAG_NOT_FOUND
        case 0x8b:
switchD_1400035ab_caseD_8b:
          return "ERROR_TAG_NOT_PRESENT";  // ERROR_TAG_NOT_PRESENT
        case 0x8c:
switchD_1400035ab_caseD_8c:
          return "ERROR_DUPLICATE_TAG";  // ERROR_DUPLICATE_TAG
        case 0x8d:
switchD_1400035ab_caseD_8d:
          return "ERROR_PROFILE_NOT_ASSOCIATED_WITH_DEVICE";  // ERROR_PROFILE_NOT_ASSOCIATED_WITH_DEVICE
        case 0x8e:
switchD_1400035ab_caseD_8e:
          return "ERROR_PROFILE_NOT_FOUND";  // ERROR_PROFILE_NOT_FOUND
        case 0x8f:
switchD_1400035ab_caseD_8f:
          return "ERROR_INVALID_COLORSPACE";  // ERROR_INVALID_COLORSPACE
        case 0x90:
switchD_1400035ab_caseD_90:
          return "ERROR_ICM_NOT_ENABLED";  // ERROR_ICM_NOT_ENABLED
        case 0x91:
switchD_1400035ab_caseD_91:
          return "ERROR_DELETING_ICM_XFORM";  // ERROR_DELETING_ICM_XFORM
        case 0x92:
switchD_1400035ab_caseD_92:
          return "ERROR_INVALID_TRANSFORM";  // ERROR_INVALID_TRANSFORM
        case 0x93:
switchD_1400035ab_caseD_93:
          return "ERROR_COLORSPACE_MISMATCH";  // ERROR_COLORSPACE_MISMATCH
        case 0x94:
switchD_1400035ab_caseD_94:
          return "ERROR_INVALID_COLORINDEX";  // ERROR_INVALID_COLORINDEX
        case 0x95:
switchD_1400035ab_caseD_95:
          return "ERROR_CONNECTED_OTHER_PASSWORD";  // ERROR_CONNECTED_OTHER_PASSWORD
        case 0x96:
switchD_1400035ab_caseD_96:
          return "ERROR_CONNECTED_OTHER_PASSWORD_DEFAULT";  // ERROR_CONNECTED_OTHER_PASSWORD_DEFAULT
        }
      }
    }
    else if (error_code < -0x7ff8de75) {
      if (error_code == -0x7ff8de76) {
switchD_14000b31d_caseD_218a:
        return "ERROR_DS_CR_IMPOSSIBLE_TO_VALIDATE_V2";  // ERROR_DS_CR_IMPOSSIBLE_TO_VALIDATE_V2
      }
      if (error_code < -0x7ff8dfce) {
        if (error_code == -0x7ff8dfcf) {
switchD_14000ad82_caseD_2031:
          return "ERROR_DS_ALIAS_PROBLEM";  // ERROR_DS_ALIAS_PROBLEM
        }
        if (error_code < -0x7ff8ec38) {
          if (error_code == -0x7ff8ec39) {
switchD_14000a530_caseD_13c7:
            return "ERROR_CLUSTER_NETWORK_ALREADY_ONLINE";  // ERROR_CLUSTER_NETWORK_ALREADY_ONLINE
          }
          if (error_code < -0x7ff8ef11) {
            if (error_code == -0x7ff8ef12) {
LAB_14000a323:
              return "ERROR_UNEXPECTED_OMID";  // ERROR_UNEXPECTED_OMID
            }
            if (error_code < -0x7ff8ef8c) {
              if (error_code == -0x7ff8ef8d) {
LAB_14000a165:
                return "ERROR_WMI_INVALID_REGINFO";  // ERROR_WMI_INVALID_REGINFO
              }
              if (error_code < -0x7ff8f05f) {
                if (error_code == -0x7ff8f060) {
LAB_14000a027:
                  return "ERROR_WINS_INTERNAL";  // ERROR_WINS_INTERNAL
                }
                if (error_code < -0x7ff8f442) {
                  if (error_code == -0x7ff8f443) {
LAB_140009fc4:
                    return "ERROR_PRINT_PROCESSOR_ALREADY_INSTALLED";  // ERROR_PRINT_PROCESSOR_ALREADY_INSTALLED
                  }
                  if (error_code == -0x7ff8f736) {
LAB_140009edc:
                    return "ERROR_NOT_CONNECTED";  // ERROR_NOT_CONNECTED
                  }
                  if (error_code == -0x7ff8f69f) {
LAB_140009ed4:
                    return "ERROR_OPEN_FILES";  // ERROR_OPEN_FILES
                  }
                  if (error_code == -0x7ff8f69e) goto LAB_140009f1c;
                  if (error_code == -0x7ff8f69c) goto LAB_140009f89;
                  if (error_code == -0x7ff8f448) goto LAB_140009f81;
                  if (error_code == -0x7ff8f447) goto LAB_140009f79;
                  if (error_code == -0x7ff8f446) goto LAB_140009f71;
                  if (error_code == -0x7ff8f445) goto LAB_140009f69;
                  if (error_code == -0x7ff8f444) goto LAB_14000369a;
                }
                else {
                  if (error_code == -0x7ff8f442) {
LAB_140009fbc:
                    return "ERROR_PRINT_MONITOR_ALREADY_INSTALLED";  // ERROR_PRINT_MONITOR_ALREADY_INSTALLED
                  }
                  if (error_code == -0x7ff8f441) {
LAB_140009fb4:
                    return "ERROR_INVALID_PRINT_MONITOR";  // ERROR_INVALID_PRINT_MONITOR
                  }
                  if (error_code == -0x7ff8f440) {
LAB_140009fac:
                    return "ERROR_PRINT_MONITOR_IN_USE";  // ERROR_PRINT_MONITOR_IN_USE
                  }
                  if (error_code == -0x7ff8f43f) goto LAB_140009fcc;
                  if (error_code == -0x7ff8f43e) goto LAB_14000a047;
                  if (error_code == -0x7ff8f43d) goto LAB_14000a03f;
                  if (error_code == -0x7ff8f43c) goto LAB_14000a037;
                  if (error_code == -0x7ff8f43b) goto LAB_14000a02f;
                  if (error_code == -0x7ff8f43a) goto LAB_14000370e;
                }
              }
              else if (error_code < -0x7ff8ef95) {
                if (error_code == -0x7ff8ef96) {
LAB_14000a0e3:
                  return "ERROR_WMI_ITEMID_NOT_FOUND";  // ERROR_WMI_ITEMID_NOT_FOUND
                }
                if (error_code == -0x7ff8f05f) {
LAB_14000a01f:
                  return "ERROR_CAN_NOT_DEL_LOCAL_WINS";  // ERROR_CAN_NOT_DEL_LOCAL_WINS
                }
                if (error_code == -0x7ff8f05e) {
LAB_14000a017:
                  return "ERROR_STATIC_INIT";  // ERROR_STATIC_INIT
                }
                if (error_code == -0x7ff8f05d) {
LAB_14000a00f:
                  return "ERROR_INC_BACKUP";  // ERROR_INC_BACKUP
                }
                if (error_code == -0x7ff8f05c) goto LAB_14000a04f;
                if (error_code == -0x7ff8f05b) goto LAB_14000a0db;
                if (error_code == -0x7ff8f05a) goto LAB_14000a0d3;
                if (error_code == -0x7ff8effc) goto LAB_14000a0cb;
                if (error_code == -0x7ff8ef98) goto LAB_14000a0c3;
                if (error_code == -0x7ff8ef97) goto LAB_14000a0bb;
              }
              else {
                if (error_code == -0x7ff8ef95) {
LAB_14000a11e:
                  return "ERROR_WMI_TRY_AGAIN";  // ERROR_WMI_TRY_AGAIN
                }
                if (error_code == -0x7ff8ef94) {
LAB_14000a116:
                  return "ERROR_WMI_DP_NOT_FOUND";  // ERROR_WMI_DP_NOT_FOUND
                }
                if (error_code == -0x7ff8ef93) {
LAB_14000a10e:
                  return "ERROR_WMI_UNRESOLVED_INSTANCE_REF";  // ERROR_WMI_UNRESOLVED_INSTANCE_REF
                }
                if (error_code == -0x7ff8ef92) {
LAB_14000a106:
                  return "ERROR_WMI_ALREADY_ENABLED";  // ERROR_WMI_ALREADY_ENABLED
                }
                if (error_code == -0x7ff8ef91) goto LAB_14000a126;
                if (error_code == -0x7ff8ef90) goto LAB_14000a175;
                if (error_code == -0x7ff8ef8f) goto LAB_14000a16d;
                if (error_code == -0x7ff8ef8e) goto LAB_1400037f6;
              }
            }
            else if (error_code < -0x7ff8ef24) {
              if (error_code == -0x7ff8ef25) {
switchD_14000a1eb_caseD_10db:
                return "ERROR_MEDIA_INCOMPATIBLE";  // ERROR_MEDIA_INCOMPATIBLE
              }
              if (error_code < -0x7ff8ef2d) {
                if (error_code == -0x7ff8ef2e) goto switchD_14000a1eb_caseD_10d2;
                if (error_code == -0x7ff8ef8c) {
LAB_14000a15d:
                  return "ERROR_WMI_ALREADY_DISABLED";  // ERROR_WMI_ALREADY_DISABLED
                }
                if (error_code == -0x7ff8ef8b) goto LAB_14000a17d;
                if (error_code == -0x7ff8ef8a) goto LAB_14000a1b8;
                if (error_code == -0x7ff8ef34) goto LAB_14000a1b0;
                if (error_code == -0x7ff8ef33) goto LAB_14000a1a8;
                if (error_code == -0x7ff8ef32) goto LAB_14000a1a0;
                if (error_code == -0x7ff8ef31) goto LAB_14000a1c0;
                if (error_code == -0x7ff8ef30) goto switchD_14000a1eb_caseD_10d0;
                if (error_code == -0x7ff8ef2f) goto switchD_14000a1eb_caseD_10d1;
              }
              else {
                if (error_code == -0x7ff8ef2d) goto switchD_14000a1eb_caseD_10d3;
                if (error_code == -0x7ff8ef2c) goto switchD_14000a1eb_caseD_10d4;
                if (error_code == -0x7ff8ef2b) goto switchD_14000a1eb_caseD_10d5;
                if (error_code == -0x7ff8ef2a) goto switchD_14000a1eb_caseD_10d6;
                if (error_code == -0x7ff8ef29) goto switchD_14000a1eb_caseD_10d7;
                if (error_code == -0x7ff8ef28) goto switchD_14000a1eb_caseD_10d8;
                if (error_code == -0x7ff8ef27) goto switchD_14000a1eb_caseD_10d9;
                if (error_code == -0x7ff8ef26) goto switchD_14000a1eb_caseD_10da;
              }
            }
            else {
              switch(error_code) {
              case -0x7ff8ef24:
switchD_14000391f_caseD_800710dc:
                return "ERROR_RESOURCE_NOT_PRESENT";  // ERROR_RESOURCE_NOT_PRESENT
              case -0x7ff8ef23:
switchD_14000391f_caseD_800710dd:
                return "ERROR_INVALID_OPERATION";  // ERROR_INVALID_OPERATION
              case -0x7ff8ef22:
switchD_14000391f_caseD_800710de:
                return "ERROR_MEDIA_NOT_AVAILABLE";  // ERROR_MEDIA_NOT_AVAILABLE
              case -0x7ff8ef21:
switchD_14000391f_caseD_800710df:
                return "ERROR_DEVICE_NOT_AVAILABLE";  // ERROR_DEVICE_NOT_AVAILABLE
              case -0x7ff8ef20:
switchD_14000391f_caseD_800710e0:
                return "ERROR_REQUEST_REFUSED";  // ERROR_REQUEST_REFUSED
              case -0x7ff8ef1f:
switchD_14000391f_caseD_800710e1:
                return "ERROR_INVALID_DRIVE_OBJECT";  // ERROR_INVALID_DRIVE_OBJECT
              case -0x7ff8ef1e:
switchD_14000391f_caseD_800710e2:
                return "ERROR_LIBRARY_FULL";  // ERROR_LIBRARY_FULL
              case -0x7ff8ef1d:
switchD_14000391f_caseD_800710e3:
                return "ERROR_MEDIUM_NOT_ACCESSIBLE";  // ERROR_MEDIUM_NOT_ACCESSIBLE
              case -0x7ff8ef1c:
                goto switchD_14000391f_caseD_800710e4;
              case -0x7ff8ef1b:
switchD_14000391f_caseD_800710e5:
                return "ERROR_UNABLE_TO_INVENTORY_DRIVE";  // ERROR_UNABLE_TO_INVENTORY_DRIVE
              case -0x7ff8ef1a:
switchD_14000391f_caseD_800710e6:
                return "ERROR_UNABLE_TO_INVENTORY_SLOT";  // ERROR_UNABLE_TO_INVENTORY_SLOT
              case -0x7ff8ef19:
switchD_14000391f_caseD_800710e7:
                return "ERROR_UNABLE_TO_INVENTORY_TRANSPORT";  // ERROR_UNABLE_TO_INVENTORY_TRANSPORT
              case -0x7ff8ef18:
switchD_14000391f_caseD_800710e8:
                return "ERROR_TRANSPORT_FULL";  // ERROR_TRANSPORT_FULL
              case -0x7ff8ef17:
switchD_14000391f_caseD_800710e9:
                return "ERROR_CONTROLLING_IEPORT";  // ERROR_CONTROLLING_IEPORT
              case -0x7ff8ef16:
switchD_14000391f_caseD_800710ea:
                return "ERROR_UNABLE_TO_EJECT_MOUNTED_MEDIA";  // ERROR_UNABLE_TO_EJECT_MOUNTED_MEDIA
              case -0x7ff8ef15:
switchD_14000391f_caseD_800710eb:
                return "ERROR_CLEANER_SLOT_SET";  // ERROR_CLEANER_SLOT_SET
              case -0x7ff8ef14:
switchD_14000391f_caseD_800710ec:
                return "ERROR_CLEANER_SLOT_NOT_SET";  // ERROR_CLEANER_SLOT_NOT_SET
              case -0x7ff8ef13:
switchD_14000391f_caseD_800710ed:
                return "ERROR_CLEANER_CARTRIDGE_SPENT";  // ERROR_CLEANER_CARTRIDGE_SPENT
              }
            }
          }
          else if (error_code < -0x7ff8ec5f) {
            if (error_code == -0x7ff8ec60) goto switchD_14000a530_caseD_13a0;
            if (error_code < -0x7ff8ec72) {
              if (error_code == -0x7ff8ec73) {
LAB_14000a43c:
                return "ERROR_HOST_NODE_NOT_AVAILABLE";  // ERROR_HOST_NODE_NOT_AVAILABLE
              }
              if (error_code < -0x7ff8eed9) {
                if (error_code == -0x7ff8eeda) goto LAB_14000a3a7;
                if (error_code == -0x7ff8ef11) goto LAB_14000a39f;
                if (error_code == -0x7ff8ef10) goto LAB_14000a397;
                if (error_code == -0x7ff8ef0f) goto LAB_14000a38f;
                if (error_code == -0x7ff8ef0e) goto LAB_14000a387;
                if (error_code == -0x7ff8ef0d) goto LAB_14000a37f;
                if (error_code == -0x7ff8ef0c) goto LAB_14000a377;
                if (error_code == -0x7ff8ef02) goto LAB_14000a36f;
                if (error_code == -0x7ff8ef01) goto LAB_14000a367;
                if (error_code == -0x7ff8ef00) goto LAB_14000a35f;
              }
              else {
                if (error_code == -0x7ff8eed9) {
LAB_14000a40d:
                  return "ERROR_REPARSE_ATTRIBUTE_CONFLICT";  // ERROR_REPARSE_ATTRIBUTE_CONFLICT
                }
                if (error_code == -0x7ff8eed8) {
LAB_14000a405:
                  return "ERROR_INVALID_REPARSE_DATA";  // ERROR_INVALID_REPARSE_DATA
                }
                if (error_code == -0x7ff8eed7) {
LAB_14000a3fd:
                  return "ERROR_REPARSE_TAG_INVALID";  // ERROR_REPARSE_TAG_INVALID
                }
                if (error_code == -0x7ff8eed6) {
LAB_14000a3f5:
                  return "ERROR_REPARSE_TAG_MISMATCH";  // ERROR_REPARSE_TAG_MISMATCH
                }
                if (error_code == -0x7ff8ee6c) {
LAB_14000a3ed:
                  return "ERROR_VOLUME_NOT_SIS_ENABLED";  // ERROR_VOLUME_NOT_SIS_ENABLED
                }
                if (error_code == -0x7ff8ec77) goto LAB_14000a415;
                if (error_code == -0x7ff8ec76) goto LAB_14000a44c;
                if (error_code == -0x7ff8ec75) goto LAB_14000a444;
                if (error_code == -0x7ff8ec74) goto LAB_140003a33;
              }
            }
            else {
              switch(error_code) {
              case -0x7ff8ec72:
switchD_140003a5e_caseD_8007138e:
                return "ERROR_RESOURCE_NOT_AVAILABLE";  // ERROR_RESOURCE_NOT_AVAILABLE
              case -0x7ff8ec71:
switchD_140003a5e_caseD_8007138f:
                return "ERROR_RESOURCE_NOT_FOUND";  // ERROR_RESOURCE_NOT_FOUND
              case -0x7ff8ec70:
switchD_140003a5e_caseD_80071390:
                return "ERROR_SHUTDOWN_CLUSTER";  // ERROR_SHUTDOWN_CLUSTER
              case -0x7ff8ec6f:
switchD_140003a5e_caseD_80071391:
                return "ERROR_CANT_EVICT_ACTIVE_NODE";  // ERROR_CANT_EVICT_ACTIVE_NODE
              case -0x7ff8ec6e:
switchD_140003a5e_caseD_80071392:
                return "ERROR_OBJECT_ALREADY_EXISTS";  // ERROR_OBJECT_ALREADY_EXISTS
              case -0x7ff8ec6d:
switchD_140003a5e_caseD_80071393:
                return "ERROR_OBJECT_IN_LIST";  // ERROR_OBJECT_IN_LIST
              case -0x7ff8ec6c:
switchD_140003a5e_caseD_80071394:
                return "ERROR_GROUP_NOT_AVAILABLE";  // ERROR_GROUP_NOT_AVAILABLE
              case -0x7ff8ec6b:
switchD_140003a5e_caseD_80071395:
                return "ERROR_GROUP_NOT_FOUND";  // ERROR_GROUP_NOT_FOUND
              case -0x7ff8ec6a:
switchD_140003a5e_caseD_80071396:
                return "ERROR_GROUP_NOT_ONLINE";  // ERROR_GROUP_NOT_ONLINE
              case -0x7ff8ec69:
switchD_140003a5e_caseD_80071397:
                return "ERROR_HOST_NODE_NOT_RESOURCE_OWNER";  // ERROR_HOST_NODE_NOT_RESOURCE_OWNER
              case -0x7ff8ec68:
switchD_140003a5e_caseD_80071398:
                return "ERROR_HOST_NODE_NOT_GROUP_OWNER";  // ERROR_HOST_NODE_NOT_GROUP_OWNER
              case -0x7ff8ec67:
                goto switchD_140003a5e_caseD_80071399;
              case -0x7ff8ec66:
                goto switchD_140003a5e_caseD_8007139a;
              case -0x7ff8ec65:
                goto switchD_140003a5e_caseD_8007139b;
              case -0x7ff8ec64:
                goto switchD_140003a5e_caseD_8007139c;
              case -0x7ff8ec63:
                goto switchD_140003a5e_caseD_8007139d;
              case -0x7ff8ec62:
                goto switchD_140003a5e_caseD_8007139e;
              case -0x7ff8ec61:
                goto switchD_140003a5e_caseD_8007139f;
              }
            }
          }
          else {
            switch(error_code) {
            case -0x7ff8ec5f:
              goto switchD_140003a83_caseD_800713a1;
            case -0x7ff8ec5e:
              goto switchD_140003a83_caseD_800713a2;
            case -0x7ff8ec5d:
              goto switchD_140003a83_caseD_800713a3;
            case -0x7ff8ec5c:
              goto switchD_140003a83_caseD_800713a4;
            case -0x7ff8ec5b:
              goto switchD_140003a83_caseD_800713a5;
            case -0x7ff8ec5a:
              goto switchD_140003a83_caseD_800713a6;
            case -0x7ff8ec59:
              goto switchD_140003a83_caseD_800713a7;
            case -0x7ff8ec58:
              goto switchD_140003a83_caseD_800713a8;
            case -0x7ff8ec57:
              goto switchD_140003a83_caseD_800713a9;
            case -0x7ff8ec56:
              goto switchD_140003a83_caseD_800713aa;
            case -0x7ff8ec55:
              goto switchD_140003a83_caseD_800713ab;
            case -0x7ff8ec54:
              goto switchD_140003a83_caseD_800713ac;
            case -0x7ff8ec53:
              goto switchD_140003a83_caseD_800713ad;
            case -0x7ff8ec52:
              goto switchD_140003a83_caseD_800713ae;
            case -0x7ff8ec51:
              goto switchD_140003a83_caseD_800713af;
            case -0x7ff8ec50:
              goto switchD_140003a83_caseD_800713b0;
            case -0x7ff8ec4f:
              goto switchD_140003a83_caseD_800713b1;
            case -0x7ff8ec4e:
              goto switchD_140003a83_caseD_800713b2;
            case -0x7ff8ec4d:
              goto switchD_140003a83_caseD_800713b3;
            case -0x7ff8ec4c:
              goto switchD_140003a83_caseD_800713b4;
            case -0x7ff8ec4b:
              goto switchD_140003a83_caseD_800713b5;
            case -0x7ff8ec4a:
              goto switchD_140003a83_caseD_800713b6;
            case -0x7ff8ec49:
              goto switchD_140003a83_caseD_800713b7;
            case -0x7ff8ec48:
              goto switchD_140003a83_caseD_800713b8;
            case -0x7ff8ec47:
              goto switchD_140003a83_caseD_800713b9;
            case -0x7ff8ec46:
              goto switchD_140003a83_caseD_800713ba;
            case -0x7ff8ec45:
              goto switchD_140003a83_caseD_800713bb;
            case -0x7ff8ec44:
              goto switchD_140003a83_caseD_800713bc;
            case -0x7ff8ec43:
              goto switchD_140003a83_caseD_800713bd;
            case -0x7ff8ec42:
              goto switchD_140003a83_caseD_800713be;
            case -0x7ff8ec40:
              goto switchD_140003a83_caseD_800713c0;
            case -0x7ff8ec3f:
              goto switchD_140003a83_caseD_800713c1;
            case -0x7ff8ec3e:
              goto switchD_140003a83_caseD_800713c2;
            case -0x7ff8ec3d:
              goto switchD_140003a83_caseD_800713c3;
            case -0x7ff8ec3c:
              goto switchD_140003a83_caseD_800713c4;
            case -0x7ff8ec3b:
              goto switchD_140003a83_caseD_800713c5;
            case -0x7ff8ec3a:
              goto switchD_140003a83_caseD_800713c6;
            }
          }
        }
        else if (error_code < -0x7ff8e8fd) {
          if (error_code == -0x7ff8e8fe) goto LAB_14000a76a;
          switch(error_code) {
          case -0x7ff8ec38:
            goto switchD_140003ab7_caseD_800713c8;
          case -0x7ff8ec37:
            goto switchD_140003ab7_caseD_800713c9;
          case -0x7ff8ec36:
            goto switchD_140003ab7_caseD_800713ca;
          case -0x7ff8ec35:
            goto switchD_140003ab7_caseD_800713cb;
          case -0x7ff8ec34:
            goto switchD_140003ab7_caseD_800713cc;
          case -0x7ff8ec33:
            goto switchD_140003ab7_caseD_800713cd;
          case -0x7ff8ec32:
            goto switchD_140003ab7_caseD_800713ce;
          case -0x7ff8ec31:
            goto switchD_140003ab7_caseD_800713cf;
          case -0x7ff8ec30:
            goto switchD_140003ab7_caseD_800713d0;
          case -0x7ff8ec2f:
            goto switchD_140003ab7_caseD_800713d1;
          case -0x7ff8ec2e:
            goto switchD_140003ab7_caseD_800713d2;
          case -0x7ff8ec2d:
            goto switchD_140003ab7_caseD_800713d3;
          case -0x7ff8ec2c:
            goto switchD_140003ab7_caseD_800713d4;
          case -0x7ff8ec2b:
            goto switchD_140003ab7_caseD_800713d5;
          case -0x7ff8ec2a:
            goto switchD_140003ab7_caseD_800713d6;
          case -0x7ff8ec29:
            goto switchD_140003ab7_caseD_800713d7;
          case -0x7ff8ec28:
            goto switchD_140003ab7_caseD_800713d8;
          case -0x7ff8ec27:
            goto switchD_140003ab7_caseD_800713d9;
          case -0x7ff8ec26:
            goto switchD_140003ab7_caseD_800713da;
          case -0x7ff8ec25:
            goto switchD_140003ab7_caseD_800713db;
          case -0x7ff8ec24:
            goto switchD_140003ab7_caseD_800713dc;
          case -0x7ff8ec23:
            goto switchD_140003ab7_caseD_800713dd;
          case -0x7ff8ec22:
            goto switchD_140003ab7_caseD_800713de;
          case -0x7ff8ec21:
            goto switchD_140003ab7_caseD_800713df;
          case -0x7ff8ec20:
            goto switchD_140003ab7_caseD_800713e0;
          case -0x7ff8ec1f:
            goto switchD_140003ab7_caseD_800713e1;
          }
        }
        else if (error_code < -0x7ff8e472) {
          if (error_code == -0x7ff8e473) {
LAB_14000ab43:
            return "ERROR_CTX_CLIENT_LICENSE_NOT_SET";  // ERROR_CTX_CLIENT_LICENSE_NOT_SET
          }
          if (error_code < -0x7ff8e4a4) {
            if (error_code == -0x7ff8e4a5) {
LAB_14000a95d:
              return "ERROR_CTX_PD_NOT_FOUND";  // ERROR_CTX_PD_NOT_FOUND
            }
            if (error_code < -0x7ff8e88a) {
              if (error_code == -0x7ff8e88b) {
LAB_14000a86a:
                return "ERROR_WRONG_EFS";  // ERROR_WRONG_EFS
              }
              if (error_code < -0x7ff8e8f5) {
                if (error_code == -0x7ff8e8f6) {
LAB_14000a7fc:
                  return "ERROR_NODE_CANNOT_BE_CLUSTERED";  // ERROR_NODE_CANNOT_BE_CLUSTERED
                }
                if (error_code == -0x7ff8e8fd) {
LAB_14000a82c:
                  return "ERROR_CLUSTER_QUORUMLOG_NOT_FOUND";  // ERROR_CLUSTER_QUORUMLOG_NOT_FOUND
                }
                if (error_code == -0x7ff8e8fc) {
LAB_14000a824:
                  return "ERROR_CLUSTER_MEMBERSHIP_HALT";  // ERROR_CLUSTER_MEMBERSHIP_HALT
                }
                if (error_code == -0x7ff8e8fb) {
LAB_14000a81c:
                  return "ERROR_CLUSTER_INSTANCE_ID_MISMATCH";  // ERROR_CLUSTER_INSTANCE_ID_MISMATCH
                }
                if (error_code == -0x7ff8e8fa) {
LAB_14000a814:
                  return "ERROR_CLUSTER_NETWORK_NOT_FOUND_FOR_IP";  // ERROR_CLUSTER_NETWORK_NOT_FOUND_FOR_IP
                }
                if (error_code == -0x7ff8e8f9) {
LAB_14000a80c:
                  return "ERROR_CLUSTER_PROPERTY_DATA_TYPE_MISMATCH";  // ERROR_CLUSTER_PROPERTY_DATA_TYPE_MISMATCH
                }
                if (error_code == -0x7ff8e8f8) {
LAB_14000a804:
                  return "ERROR_CLUSTER_EVICT_WITHOUT_CLEANUP";  // ERROR_CLUSTER_EVICT_WITHOUT_CLEANUP
                }
                if (error_code == -0x7ff8e8f7) {
LAB_140003b55:
                  return "ERROR_CLUSTER_PARAMETER_MISMATCH";  // ERROR_CLUSTER_PARAMETER_MISMATCH
                }
              }
              else {
                if (error_code == -0x7ff8e8f5) {
LAB_14000a834:
                  return "ERROR_CLUSTER_WRONG_OS_VERSION";  // ERROR_CLUSTER_WRONG_OS_VERSION
                }
                if (error_code == -0x7ff8e8f4) {
LAB_14000a892:
                  return "ERROR_CLUSTER_CANT_CREATE_DUP_CLUSTER_NAME";  // ERROR_CLUSTER_CANT_CREATE_DUP_CLUSTER_NAME
                }
                if (error_code == -0x7ff8e890) {
LAB_14000a88a:
                  return "ERROR_ENCRYPTION_FAILED";  // ERROR_ENCRYPTION_FAILED
                }
                if (error_code == -0x7ff8e88f) {
LAB_14000a882:
                  return "ERROR_DECRYPTION_FAILED";  // ERROR_DECRYPTION_FAILED
                }
                if (error_code == -0x7ff8e88e) {
LAB_14000a87a:
                  return "ERROR_FILE_ENCRYPTED";  // ERROR_FILE_ENCRYPTED
                }
                if (error_code == -0x7ff8e88d) {
LAB_14000a872:
                  return "ERROR_NO_RECOVERY_POLICY";  // ERROR_NO_RECOVERY_POLICY
                }
                if (error_code == -0x7ff8e88c) {
LAB_140003bb1:
                  return "ERROR_NO_EFS";  // ERROR_NO_EFS
                }
              }
            }
            else if (error_code < -0x7ff8e819) {
              if (error_code == -0x7ff8e81a) {
LAB_14000a975:
                return "ERROR_NO_BROWSER_SERVERS_FOUND";  // ERROR_NO_BROWSER_SERVERS_FOUND
              }
              switch(error_code) {
              case -0x7ff8e88a:
                goto switchD_140003beb_caseD_80071776;
              case -0x7ff8e889:
switchD_140003beb_caseD_80071777:
                return "ERROR_FILE_NOT_ENCRYPTED";  // ERROR_FILE_NOT_ENCRYPTED
              case -0x7ff8e888:
switchD_140003beb_caseD_80071778:
                return "ERROR_NOT_EXPORT_FORMAT";  // ERROR_NOT_EXPORT_FORMAT
              case -0x7ff8e887:
switchD_140003beb_caseD_80071779:
                return "ERROR_FILE_READ_ONLY";  // ERROR_FILE_READ_ONLY
              case -0x7ff8e886:
switchD_140003beb_caseD_8007177a:
                return "ERROR_DIR_EFS_DISALLOWED";  // ERROR_DIR_EFS_DISALLOWED
              case -0x7ff8e885:
switchD_140003beb_caseD_8007177b:
                return "ERROR_EFS_SERVER_NOT_TRUSTED";  // ERROR_EFS_SERVER_NOT_TRUSTED
              case -0x7ff8e884:
switchD_140003beb_caseD_8007177c:
                return "ERROR_BAD_RECOVERY_POLICY";  // ERROR_BAD_RECOVERY_POLICY
              case -0x7ff8e883:
switchD_140003beb_caseD_8007177d:
                return "ERROR_EFS_ALG_BLOB_TOO_BIG";  // ERROR_EFS_ALG_BLOB_TOO_BIG
              case -0x7ff8e882:
switchD_140003beb_caseD_8007177e:
                return "ERROR_VOLUME_NOT_SUPPORT_EFS";  // ERROR_VOLUME_NOT_SUPPORT_EFS
              case -0x7ff8e881:
switchD_140003beb_caseD_8007177f:
                return "ERROR_EFS_DISABLED";  // ERROR_EFS_DISABLED
              case -0x7ff8e880:
switchD_140003beb_caseD_80071780:
                return "ERROR_EFS_VERSION_NOT_SUPPORT";  // ERROR_EFS_VERSION_NOT_SUPPORT
              }
            }
            else {
              if (error_code == -0x7ff8e7c8) {
LAB_14000a96d:
                return "SCHED_E_SERVICE_NOT_LOCALSYSTEM";  // SCHED_E_SERVICE_NOT_LOCALSYSTEM
              }
              if (error_code == -0x7ff8e4a7) {
LAB_14000a965:
                return "ERROR_CTX_WINSTATION_NAME_INVALID";  // ERROR_CTX_WINSTATION_NAME_INVALID
              }
              if (error_code == -0x7ff8e4a6) {
LAB_140003c11:
                return "ERROR_CTX_INVALID_PD";  // ERROR_CTX_INVALID_PD
              }
            }
          }
          else {
            switch(error_code) {
            case -0x7ff8e4a4:
switchD_140003c44_caseD_80071b5c:
              return "ERROR_CTX_WD_NOT_FOUND";  // ERROR_CTX_WD_NOT_FOUND
            case -0x7ff8e4a3:
switchD_140003c44_caseD_80071b5d:
              return "ERROR_CTX_CANNOT_MAKE_EVENTLOG_ENTRY";  // ERROR_CTX_CANNOT_MAKE_EVENTLOG_ENTRY
            case -0x7ff8e4a2:
switchD_140003c44_caseD_80071b5e:
              return "ERROR_CTX_SERVICE_NAME_COLLISION";  // ERROR_CTX_SERVICE_NAME_COLLISION
            case -0x7ff8e4a1:
switchD_140003c44_caseD_80071b5f:
              return "ERROR_CTX_CLOSE_PENDING";  // ERROR_CTX_CLOSE_PENDING
            case -0x7ff8e4a0:
switchD_140003c44_caseD_80071b60:
              return "ERROR_CTX_NO_OUTBUF";  // ERROR_CTX_NO_OUTBUF
            case -0x7ff8e49f:
switchD_140003c44_caseD_80071b61:
              return "ERROR_CTX_MODEM_INF_NOT_FOUND";  // ERROR_CTX_MODEM_INF_NOT_FOUND
            case -0x7ff8e49e:
switchD_140003c44_caseD_80071b62:
              return "ERROR_CTX_INVALID_MODEMNAME";  // ERROR_CTX_INVALID_MODEMNAME
            case -0x7ff8e49d:
switchD_140003c44_caseD_80071b63:
              return "ERROR_CTX_MODEM_RESPONSE_ERROR";  // ERROR_CTX_MODEM_RESPONSE_ERROR
            case -0x7ff8e49c:
switchD_140003c44_caseD_80071b64:
              return "ERROR_CTX_MODEM_RESPONSE_TIMEOUT";  // ERROR_CTX_MODEM_RESPONSE_TIMEOUT
            case -0x7ff8e49b:
switchD_140003c44_caseD_80071b65:
              return "ERROR_CTX_MODEM_RESPONSE_NO_CARRIER";  // ERROR_CTX_MODEM_RESPONSE_NO_CARRIER
            case -0x7ff8e49a:
switchD_140003c44_caseD_80071b66:
              return "ERROR_CTX_MODEM_RESPONSE_NO_DIALTONE";  // ERROR_CTX_MODEM_RESPONSE_NO_DIALTONE
            case -0x7ff8e499:
switchD_140003c44_caseD_80071b67:
              return "ERROR_CTX_MODEM_RESPONSE_BUSY";  // ERROR_CTX_MODEM_RESPONSE_BUSY
            case -0x7ff8e498:
switchD_140003c44_caseD_80071b68:
              return "ERROR_CTX_MODEM_RESPONSE_VOICE";  // ERROR_CTX_MODEM_RESPONSE_VOICE
            case -0x7ff8e497:
switchD_140003c44_caseD_80071b69:
              return "ERROR_CTX_TD_ERROR";  // ERROR_CTX_TD_ERROR
            case -0x7ff8e492:
switchD_140003c44_caseD_80071b6e:
              return "ERROR_CTX_WINSTATION_NOT_FOUND";  // ERROR_CTX_WINSTATION_NOT_FOUND
            case -0x7ff8e491:
switchD_140003c44_caseD_80071b6f:
              return "ERROR_CTX_WINSTATION_ALREADY_EXISTS";  // ERROR_CTX_WINSTATION_ALREADY_EXISTS
            case -0x7ff8e490:
switchD_140003c44_caseD_80071b70:
              return "ERROR_CTX_WINSTATION_BUSY";  // ERROR_CTX_WINSTATION_BUSY
            case -0x7ff8e48f:
switchD_140003c44_caseD_80071b71:
              return "ERROR_CTX_BAD_VIDEO_MODE";  // ERROR_CTX_BAD_VIDEO_MODE
            case -0x7ff8e485:
switchD_140003c44_caseD_80071b7b:
              return "ERROR_CTX_GRAPHICS_INVALID";  // ERROR_CTX_GRAPHICS_INVALID
            case -0x7ff8e483:
switchD_140003c44_caseD_80071b7d:
              return "ERROR_CTX_LOGON_DISABLED";  // ERROR_CTX_LOGON_DISABLED
            case -0x7ff8e482:
switchD_140003c44_caseD_80071b7e:
              return "ERROR_CTX_NOT_CONSOLE";  // ERROR_CTX_NOT_CONSOLE
            case -0x7ff8e480:
switchD_140003c44_caseD_80071b80:
              return "ERROR_CTX_CLIENT_QUERY_TIMEOUT";  // ERROR_CTX_CLIENT_QUERY_TIMEOUT
            case -0x7ff8e47f:
switchD_140003c44_caseD_80071b81:
              return "ERROR_CTX_CONSOLE_DISCONNECT";  // ERROR_CTX_CONSOLE_DISCONNECT
            case -0x7ff8e47e:
switchD_140003c44_caseD_80071b82:
              return "ERROR_CTX_CONSOLE_CONNECT";  // ERROR_CTX_CONSOLE_CONNECT
            case -0x7ff8e47c:
switchD_140003c44_caseD_80071b84:
              return "ERROR_CTX_SHADOW_DENIED";  // ERROR_CTX_SHADOW_DENIED
            case -0x7ff8e47b:
switchD_140003c44_caseD_80071b85:
              return "ERROR_CTX_WINSTATION_ACCESS_DENIED";  // ERROR_CTX_WINSTATION_ACCESS_DENIED
            case -0x7ff8e477:
switchD_140003c44_caseD_80071b89:
              return "ERROR_CTX_INVALID_WD";  // ERROR_CTX_INVALID_WD
            case -0x7ff8e476:
switchD_140003c44_caseD_80071b8a:
              return "ERROR_CTX_SHADOW_INVALID";  // ERROR_CTX_SHADOW_INVALID
            case -0x7ff8e475:
switchD_140003c44_caseD_80071b8b:
              return "ERROR_CTX_SHADOW_DISABLED";  // ERROR_CTX_SHADOW_DISABLED
            case -0x7ff8e474:
switchD_140003c44_caseD_80071b8c:
              return "ERROR_CTX_CLIENT_LICENSE_IN_USE";  // ERROR_CTX_CLIENT_LICENSE_IN_USE
            }
          }
        }
        else if (error_code < -0x7ff8dfee) {
          if (error_code == -0x7ff8dfef) {
LAB_14000ad4f:
            return "ERROR_DS_NO_MORE_RIDS";  // ERROR_DS_NO_MORE_RIDS
          }
          if (error_code < -0x7ff8e0b4) {
            if (error_code == -0x7ff8e0b5) {
LAB_14000ac60:
              return "FRS_ERR_CHILD_TO_PARENT_COMM";  // FRS_ERR_CHILD_TO_PARENT_COMM
            }
            if (error_code < -0x7ff8e0bc) {
              if (error_code == -0x7ff8e0bd) {
LAB_14000abf2:
                return "FRS_ERR_STOPPING_SERVICE";  // FRS_ERR_STOPPING_SERVICE
              }
              if (error_code == -0x7ff8e472) {
LAB_14000ab3b:
                return "ERROR_CTX_LICENSE_NOT_AVAILABLE";  // ERROR_CTX_LICENSE_NOT_AVAILABLE
              }
              if (error_code == -0x7ff8e471) {
LAB_14000ab33:
                return "ERROR_CTX_LICENSE_CLIENT_INVALID";  // ERROR_CTX_LICENSE_CLIENT_INVALID
              }
              if (error_code == -0x7ff8e470) {
LAB_14000ab2b:
                return "ERROR_CTX_LICENSE_EXPIRED";  // ERROR_CTX_LICENSE_EXPIRED
              }
              if (error_code == -0x7ff8e46f) goto LAB_14000ab63;
              if (error_code == -0x7ff8e46e) goto LAB_14000ac02;
              if (error_code == -0x7ff8e0bf) goto LAB_14000abfa;
              if (error_code == -0x7ff8e0be) goto LAB_140003ccf;
            }
            else {
              if (error_code == -0x7ff8e0bc) {
LAB_14000abea:
                return "FRS_ERR_INTERNAL_API";  // FRS_ERR_INTERNAL_API
              }
              if (error_code == -0x7ff8e0bb) {
LAB_14000abe2:
                return "FRS_ERR_INTERNAL";  // FRS_ERR_INTERNAL
              }
              if (error_code == -0x7ff8e0ba) {
LAB_14000abda:
                return "FRS_ERR_SERVICE_COMM";  // FRS_ERR_SERVICE_COMM
              }
              if (error_code == -0x7ff8e0b9) {
LAB_14000abd2:
                return "FRS_ERR_INSUFFICIENT_PRIV";  // FRS_ERR_INSUFFICIENT_PRIV
              }
              if (error_code == -0x7ff8e0b8) goto LAB_14000ac0a;
              if (error_code == -0x7ff8e0b7) goto LAB_14000ac68;
              if (error_code == -0x7ff8e0b6) goto LAB_140003d2b;
            }
          }
          else if (error_code < -0x7ff8dff6) {
            if (error_code == -0x7ff8dff7) {
LAB_14000ace1:
              return "ERROR_DS_MEMBERSHIP_EVALUATED_LOCALLY";  // ERROR_DS_MEMBERSHIP_EVALUATED_LOCALLY
            }
            if (error_code == -0x7ff8e0b4) {
LAB_14000ac58:
              return "FRS_ERR_PARENT_TO_CHILD_COMM";  // FRS_ERR_PARENT_TO_CHILD_COMM
            }
            if (error_code == -0x7ff8e0b3) {
LAB_14000ac50:
              return "FRS_ERR_SYSVOL_POPULATE";  // FRS_ERR_SYSVOL_POPULATE
            }
            if (error_code == -0x7ff8e0b2) {
LAB_14000ac48:
              return "FRS_ERR_SYSVOL_POPULATE_TIMEOUT";  // FRS_ERR_SYSVOL_POPULATE_TIMEOUT
            }
            if (error_code == -0x7ff8e0b1) {
LAB_14000ac40:
              return "FRS_ERR_SYSVOL_IS_BUSY";  // FRS_ERR_SYSVOL_IS_BUSY
            }
            if (error_code == -0x7ff8e0b0) goto LAB_14000ac70;
            if (error_code == -0x7ff8e0af) goto LAB_14000ace9;
            if (error_code == -0x7ff8dff8) goto LAB_140003d96;
          }
          else {
            if (error_code == -0x7ff8dff6) {
LAB_14000acd9:
              return "ERROR_DS_NO_ATTRIBUTE_OR_VALUE";  // ERROR_DS_NO_ATTRIBUTE_OR_VALUE
            }
            if (error_code == -0x7ff8dff5) {
LAB_14000acd1:
              return "ERROR_DS_INVALID_ATTRIBUTE_SYNTAX";  // ERROR_DS_INVALID_ATTRIBUTE_SYNTAX
            }
            if (error_code == -0x7ff8dff4) {
LAB_14000acc9:
              return "ERROR_DS_ATTRIBUTE_TYPE_UNDEFINED";  // ERROR_DS_ATTRIBUTE_TYPE_UNDEFINED
            }
            if (error_code == -0x7ff8dff3) {
LAB_14000acc1:
              return "ERROR_DS_ATTRIBUTE_OR_VALUE_EXISTS";  // ERROR_DS_ATTRIBUTE_OR_VALUE_EXISTS
            }
            if (error_code == -0x7ff8dff2) {
LAB_14000acb9:
              return "ERROR_DS_BUSY";  // ERROR_DS_BUSY
            }
            if (error_code == -0x7ff8dff1) goto LAB_14000acf1;
            if (error_code == -0x7ff8dff0) goto LAB_140003df2;
          }
        }
        else {
          switch(error_code) {
          case -0x7ff8dfee:
switchD_140003e1d_caseD_80072012:
            return "ERROR_DS_INCORRECT_ROLE_OWNER";  // ERROR_DS_INCORRECT_ROLE_OWNER
          case -0x7ff8dfed:
switchD_140003e1d_caseD_80072013:
            return "ERROR_DS_RIDMGR_INIT_ERROR";  // ERROR_DS_RIDMGR_INIT_ERROR
          case -0x7ff8dfec:
switchD_140003e1d_caseD_80072014:
            return "ERROR_DS_OBJ_CLASS_VIOLATION";  // ERROR_DS_OBJ_CLASS_VIOLATION
          case -0x7ff8dfeb:
switchD_140003e1d_caseD_80072015:
            return "ERROR_DS_CANT_ON_NON_LEAF";  // ERROR_DS_CANT_ON_NON_LEAF
          case -0x7ff8dfea:
switchD_140003e1d_caseD_80072016:
            return "ERROR_DS_CANT_ON_RDN";  // ERROR_DS_CANT_ON_RDN
          case -0x7ff8dfe9:
switchD_140003e1d_caseD_80072017:
            return "ERROR_DS_CANT_MOD_OBJ_CLASS";  // ERROR_DS_CANT_MOD_OBJ_CLASS
          case -0x7ff8dfe8:
switchD_140003e1d_caseD_80072018:
            return "ERROR_DS_CROSS_DOM_MOVE_ERROR";  // ERROR_DS_CROSS_DOM_MOVE_ERROR
          case -0x7ff8dfe7:
switchD_140003e1d_caseD_80072019:
            return "ERROR_DS_GC_NOT_AVAILABLE";  // ERROR_DS_GC_NOT_AVAILABLE
          case -0x7ff8dfe6:
switchD_140003e1d_caseD_8007201a:
            return "ERROR_SHARED_POLICY";  // ERROR_SHARED_POLICY
          case -0x7ff8dfe5:
switchD_140003e1d_caseD_8007201b:
            return "ERROR_POLICY_OBJECT_NOT_FOUND";  // ERROR_POLICY_OBJECT_NOT_FOUND
          case -0x7ff8dfe4:
switchD_140003e1d_caseD_8007201c:
            return "ERROR_POLICY_ONLY_IN_DS";  // ERROR_POLICY_ONLY_IN_DS
          case -0x7ff8dfe3:
switchD_140003e1d_caseD_8007201d:
            return "ERROR_PROMOTION_ACTIVE";  // ERROR_PROMOTION_ACTIVE
          case -0x7ff8dfe2:
switchD_140003e1d_caseD_8007201e:
            return "ERROR_NO_PROMOTION_ACTIVE";  // ERROR_NO_PROMOTION_ACTIVE
          case -0x7ff8dfe0:
switchD_140003e1d_caseD_80072020:
            return "ERROR_DS_OPERATIONS_ERROR";  // ERROR_DS_OPERATIONS_ERROR
          case -0x7ff8dfdf:
switchD_140003e1d_caseD_80072021:
            return "ERROR_DS_PROTOCOL_ERROR";  // ERROR_DS_PROTOCOL_ERROR
          case -0x7ff8dfde:
switchD_140003e1d_caseD_80072022:
            return "ERROR_DS_TIMELIMIT_EXCEEDED";  // ERROR_DS_TIMELIMIT_EXCEEDED
          case -0x7ff8dfdd:
switchD_140003e1d_caseD_80072023:
            return "ERROR_DS_SIZELIMIT_EXCEEDED";  // ERROR_DS_SIZELIMIT_EXCEEDED
          case -0x7ff8dfdc:
switchD_140003e1d_caseD_80072024:
            return "ERROR_DS_ADMIN_LIMIT_EXCEEDED";  // ERROR_DS_ADMIN_LIMIT_EXCEEDED
          case -0x7ff8dfdb:
switchD_140003e1d_caseD_80072025:
            return "ERROR_DS_COMPARE_FALSE";  // ERROR_DS_COMPARE_FALSE
          case -0x7ff8dfda:
switchD_140003e1d_caseD_80072026:
            return "ERROR_DS_COMPARE_TRUE";  // ERROR_DS_COMPARE_TRUE
          case -0x7ff8dfd9:
switchD_140003e1d_caseD_80072027:
            return "ERROR_DS_AUTH_METHOD_NOT_SUPPORTED";  // ERROR_DS_AUTH_METHOD_NOT_SUPPORTED
          case -0x7ff8dfd8:
switchD_140003e1d_caseD_80072028:
            return "ERROR_DS_STRONG_AUTH_REQUIRED";  // ERROR_DS_STRONG_AUTH_REQUIRED
          case -0x7ff8dfd7:
switchD_140003e1d_caseD_80072029:
            return "ERROR_DS_INAPPROPRIATE_AUTH";  // ERROR_DS_INAPPROPRIATE_AUTH
          case -0x7ff8dfd6:
switchD_140003e1d_caseD_8007202a:
            return "ERROR_DS_AUTH_UNKNOWN";  // ERROR_DS_AUTH_UNKNOWN
          case -0x7ff8dfd5:
switchD_140003e1d_caseD_8007202b:
            return "ERROR_DS_REFERRAL";  // ERROR_DS_REFERRAL
          case -0x7ff8dfd4:
switchD_140003e1d_caseD_8007202c:
            return "ERROR_DS_UNAVAILABLE_CRIT_EXTENSION";  // ERROR_DS_UNAVAILABLE_CRIT_EXTENSION
          case -0x7ff8dfd3:
switchD_140003e1d_caseD_8007202d:
            return "ERROR_DS_CONFIDENTIALITY_REQUIRED";  // ERROR_DS_CONFIDENTIALITY_REQUIRED
          case -0x7ff8dfd2:
switchD_140003e1d_caseD_8007202e:
            return "ERROR_DS_INAPPROPRIATE_MATCHING";  // ERROR_DS_INAPPROPRIATE_MATCHING
          case -0x7ff8dfd1:
switchD_140003e1d_caseD_8007202f:
            return "ERROR_DS_CONSTRAINT_VIOLATION";  // ERROR_DS_CONSTRAINT_VIOLATION
          case -0x7ff8dfd0:
switchD_140003e1d_caseD_80072030:
            return "ERROR_DS_NO_SUCH_OBJECT";  // ERROR_DS_NO_SUCH_OBJECT
          }
        }
      }
      else {
        switch(error_code) {
        case -0x7ff8dfce:
switchD_140003e45_caseD_80072032:
          return "ERROR_DS_INVALID_DN_SYNTAX";  // ERROR_DS_INVALID_DN_SYNTAX
        case -0x7ff8dfcd:
switchD_140003e45_caseD_80072033:
          return "ERROR_DS_IS_LEAF";  // ERROR_DS_IS_LEAF
        case -0x7ff8dfcc:
switchD_140003e45_caseD_80072034:
          return "ERROR_DS_ALIAS_DEREF_PROBLEM";  // ERROR_DS_ALIAS_DEREF_PROBLEM
        case -0x7ff8dfcb:
switchD_140003e45_caseD_80072035:
          return "ERROR_DS_UNWILLING_TO_PERFORM";  // ERROR_DS_UNWILLING_TO_PERFORM
        case -0x7ff8dfca:
switchD_140003e45_caseD_80072036:
          return "ERROR_DS_LOOP_DETECT";  // ERROR_DS_LOOP_DETECT
        case -0x7ff8dfc9:
switchD_140003e45_caseD_80072037:
          return "ERROR_DS_NAMING_VIOLATION";  // ERROR_DS_NAMING_VIOLATION
        case -0x7ff8dfc8:
switchD_140003e45_caseD_80072038:
          return "ERROR_DS_OBJECT_RESULTS_TOO_LARGE";  // ERROR_DS_OBJECT_RESULTS_TOO_LARGE
        case -0x7ff8dfc7:
switchD_140003e45_caseD_80072039:
          return "ERROR_DS_AFFECTS_MULTIPLE_DSAS";  // ERROR_DS_AFFECTS_MULTIPLE_DSAS
        case -0x7ff8dfc6:
switchD_140003e45_caseD_8007203a:
          return "ERROR_DS_SERVER_DOWN";  // ERROR_DS_SERVER_DOWN
        case -0x7ff8dfc5:
switchD_140003e45_caseD_8007203b:
          return "ERROR_DS_LOCAL_ERROR";  // ERROR_DS_LOCAL_ERROR
        case -0x7ff8dfc4:
switchD_140003e45_caseD_8007203c:
          return "ERROR_DS_ENCODING_ERROR";  // ERROR_DS_ENCODING_ERROR
        case -0x7ff8dfc3:
switchD_140003e45_caseD_8007203d:
          return "ERROR_DS_DECODING_ERROR";  // ERROR_DS_DECODING_ERROR
        case -0x7ff8dfc2:
switchD_140003e45_caseD_8007203e:
          return "ERROR_DS_FILTER_UNKNOWN";  // ERROR_DS_FILTER_UNKNOWN
        case -0x7ff8dfc1:
switchD_140003e45_caseD_8007203f:
          return "ERROR_DS_PARAM_ERROR";  // ERROR_DS_PARAM_ERROR
        case -0x7ff8dfc0:
switchD_140003e45_caseD_80072040:
          return "ERROR_DS_NOT_SUPPORTED";  // ERROR_DS_NOT_SUPPORTED
        case -0x7ff8dfbf:
switchD_140003e45_caseD_80072041:
          return "ERROR_DS_NO_RESULTS_RETURNED";  // ERROR_DS_NO_RESULTS_RETURNED
        case -0x7ff8dfbe:
switchD_140003e45_caseD_80072042:
          return "ERROR_DS_CONTROL_NOT_FOUND";  // ERROR_DS_CONTROL_NOT_FOUND
        case -0x7ff8dfbd:
switchD_140003e45_caseD_80072043:
          return "ERROR_DS_CLIENT_LOOP";  // ERROR_DS_CLIENT_LOOP
        case -0x7ff8dfbc:
switchD_140003e45_caseD_80072044:
          return "ERROR_DS_REFERRAL_LIMIT_EXCEEDED";  // ERROR_DS_REFERRAL_LIMIT_EXCEEDED
        case -0x7ff8dfbb:
switchD_140003e45_caseD_80072045:
          return "ERROR_DS_SORT_CONTROL_MISSING";  // ERROR_DS_SORT_CONTROL_MISSING
        case -0x7ff8dfba:
switchD_140003e45_caseD_80072046:
          return "ERROR_DS_OFFSET_RANGE_ERROR";  // ERROR_DS_OFFSET_RANGE_ERROR
        case -0x7ff8df93:
switchD_140003e45_caseD_8007206d:
          return "ERROR_DS_ROOT_MUST_BE_NC";  // ERROR_DS_ROOT_MUST_BE_NC
        case -0x7ff8df92:
switchD_140003e45_caseD_8007206e:
          return "ERROR_DS_ADD_REPLICA_INHIBITED";  // ERROR_DS_ADD_REPLICA_INHIBITED
        case -0x7ff8df91:
switchD_140003e45_caseD_8007206f:
          return "ERROR_DS_ATT_NOT_DEF_IN_SCHEMA";  // ERROR_DS_ATT_NOT_DEF_IN_SCHEMA
        case -0x7ff8df90:
switchD_140003e45_caseD_80072070:
          return "ERROR_DS_MAX_OBJ_SIZE_EXCEEDED";  // ERROR_DS_MAX_OBJ_SIZE_EXCEEDED
        case -0x7ff8df8f:
switchD_140003e45_caseD_80072071:
          return "ERROR_DS_OBJ_STRING_NAME_EXISTS";  // ERROR_DS_OBJ_STRING_NAME_EXISTS
        case -0x7ff8df8e:
switchD_140003e45_caseD_80072072:
          return "ERROR_DS_NO_RDN_DEFINED_IN_SCHEMA";  // ERROR_DS_NO_RDN_DEFINED_IN_SCHEMA
        case -0x7ff8df8d:
switchD_140003e45_caseD_80072073:
          return "ERROR_DS_RDN_DOESNT_MATCH_SCHEMA";  // ERROR_DS_RDN_DOESNT_MATCH_SCHEMA
        case -0x7ff8df8c:
switchD_140003e45_caseD_80072074:
          return "ERROR_DS_NO_REQUESTED_ATTS_FOUND";  // ERROR_DS_NO_REQUESTED_ATTS_FOUND
        case -0x7ff8df8b:
switchD_140003e45_caseD_80072075:
          return "ERROR_DS_USER_BUFFER_TO_SMALL";  // ERROR_DS_USER_BUFFER_TO_SMALL
        case -0x7ff8df8a:
switchD_140003e45_caseD_80072076:
          return "ERROR_DS_ATT_IS_NOT_ON_OBJ";  // ERROR_DS_ATT_IS_NOT_ON_OBJ
        case -0x7ff8df89:
switchD_140003e45_caseD_80072077:
          return "ERROR_DS_ILLEGAL_MOD_OPERATION";  // ERROR_DS_ILLEGAL_MOD_OPERATION
        case -0x7ff8df88:
switchD_140003e45_caseD_80072078:
          return "ERROR_DS_OBJ_TOO_LARGE";  // ERROR_DS_OBJ_TOO_LARGE
        case -0x7ff8df87:
switchD_140003e45_caseD_80072079:
          return "ERROR_DS_BAD_INSTANCE_TYPE";  // ERROR_DS_BAD_INSTANCE_TYPE
        case -0x7ff8df86:
switchD_140003e45_caseD_8007207a:
          return "ERROR_DS_MASTERDSA_REQUIRED";  // ERROR_DS_MASTERDSA_REQUIRED
        case -0x7ff8df85:
switchD_140003e45_caseD_8007207b:
          return "ERROR_DS_OBJECT_CLASS_REQUIRED";  // ERROR_DS_OBJECT_CLASS_REQUIRED
        case -0x7ff8df84:
switchD_140003e45_caseD_8007207c:
          return "ERROR_DS_MISSING_REQUIRED_ATT";  // ERROR_DS_MISSING_REQUIRED_ATT
        case -0x7ff8df83:
switchD_140003e45_caseD_8007207d:
          return "ERROR_DS_ATT_NOT_DEF_FOR_CLASS";  // ERROR_DS_ATT_NOT_DEF_FOR_CLASS
        case -0x7ff8df82:
switchD_140003e45_caseD_8007207e:
          return "ERROR_DS_ATT_ALREADY_EXISTS";  // ERROR_DS_ATT_ALREADY_EXISTS
        case -0x7ff8df80:
switchD_140003e45_caseD_80072080:
          return "ERROR_DS_CANT_ADD_ATT_VALUES";  // ERROR_DS_CANT_ADD_ATT_VALUES
        case -0x7ff8df7f:
switchD_140003e45_caseD_80072081:
          return "ERROR_DS_SINGLE_VALUE_CONSTRAINT";  // ERROR_DS_SINGLE_VALUE_CONSTRAINT
        case -0x7ff8df7e:
switchD_140003e45_caseD_80072082:
          return "ERROR_DS_RANGE_CONSTRAINT";  // ERROR_DS_RANGE_CONSTRAINT
        case -0x7ff8df7d:
switchD_140003e45_caseD_80072083:
          return "ERROR_DS_ATT_VAL_ALREADY_EXISTS";  // ERROR_DS_ATT_VAL_ALREADY_EXISTS
        case -0x7ff8df7c:
switchD_140003e45_caseD_80072084:
          return "ERROR_DS_CANT_REM_MISSING_ATT";  // ERROR_DS_CANT_REM_MISSING_ATT
        case -0x7ff8df7b:
switchD_140003e45_caseD_80072085:
          return "ERROR_DS_CANT_REM_MISSING_ATT_VAL";  // ERROR_DS_CANT_REM_MISSING_ATT_VAL
        case -0x7ff8df7a:
switchD_140003e45_caseD_80072086:
          return "ERROR_DS_ROOT_CANT_BE_SUBREF";  // ERROR_DS_ROOT_CANT_BE_SUBREF
        case -0x7ff8df79:
switchD_140003e45_caseD_80072087:
          return "ERROR_DS_NO_CHAINING";  // ERROR_DS_NO_CHAINING
        case -0x7ff8df78:
switchD_140003e45_caseD_80072088:
          return "ERROR_DS_NO_CHAINED_EVAL";  // ERROR_DS_NO_CHAINED_EVAL
        case -0x7ff8df77:
switchD_140003e45_caseD_80072089:
          return "ERROR_DS_NO_PARENT_OBJECT";  // ERROR_DS_NO_PARENT_OBJECT
        case -0x7ff8df76:
switchD_140003e45_caseD_8007208a:
          return "ERROR_DS_PARENT_IS_AN_ALIAS";  // ERROR_DS_PARENT_IS_AN_ALIAS
        case -0x7ff8df75:
switchD_140003e45_caseD_8007208b:
          return "ERROR_DS_CANT_MIX_MASTER_AND_REPS";  // ERROR_DS_CANT_MIX_MASTER_AND_REPS
        case -0x7ff8df74:
switchD_140003e45_caseD_8007208c:
          return "ERROR_DS_CHILDREN_EXIST";  // ERROR_DS_CHILDREN_EXIST
        case -0x7ff8df73:
switchD_140003e45_caseD_8007208d:
          return "ERROR_DS_OBJ_NOT_FOUND";  // ERROR_DS_OBJ_NOT_FOUND
        case -0x7ff8df72:
switchD_140003e45_caseD_8007208e:
          return "ERROR_DS_ALIASED_OBJ_MISSING";  // ERROR_DS_ALIASED_OBJ_MISSING
        case -0x7ff8df71:
switchD_140003e45_caseD_8007208f:
          return "ERROR_DS_BAD_NAME_SYNTAX";  // ERROR_DS_BAD_NAME_SYNTAX
        case -0x7ff8df70:
switchD_140003e45_caseD_80072090:
          return "ERROR_DS_ALIAS_POINTS_TO_ALIAS";  // ERROR_DS_ALIAS_POINTS_TO_ALIAS
        case -0x7ff8df6f:
switchD_140003e45_caseD_80072091:
          return "ERROR_DS_CANT_DEREF_ALIAS";  // ERROR_DS_CANT_DEREF_ALIAS
        case -0x7ff8df6e:
switchD_140003e45_caseD_80072092:
          return "ERROR_DS_OUT_OF_SCOPE";  // ERROR_DS_OUT_OF_SCOPE
        case -0x7ff8df6d:
switchD_140003e45_caseD_80072093:
          return "ERROR_DS_OBJECT_BEING_REMOVED";  // ERROR_DS_OBJECT_BEING_REMOVED
        case -0x7ff8df6c:
switchD_140003e45_caseD_80072094:
          return "ERROR_DS_CANT_DELETE_DSA_OBJ";  // ERROR_DS_CANT_DELETE_DSA_OBJ
        case -0x7ff8df6b:
switchD_140003e45_caseD_80072095:
          return "ERROR_DS_GENERIC_ERROR";  // ERROR_DS_GENERIC_ERROR
        case -0x7ff8df6a:
switchD_140003e45_caseD_80072096:
          return "ERROR_DS_DSA_MUST_BE_INT_MASTER";  // ERROR_DS_DSA_MUST_BE_INT_MASTER
        case -0x7ff8df69:
switchD_140003e45_caseD_80072097:
          return "ERROR_DS_CLASS_NOT_DSA";  // ERROR_DS_CLASS_NOT_DSA
        case -0x7ff8df68:
switchD_140003e45_caseD_80072098:
          return "ERROR_DS_INSUFF_ACCESS_RIGHTS";  // ERROR_DS_INSUFF_ACCESS_RIGHTS
        case -0x7ff8df67:
switchD_140003e45_caseD_80072099:
          return "ERROR_DS_ILLEGAL_SUPERIOR";  // ERROR_DS_ILLEGAL_SUPERIOR
        case -0x7ff8df66:
switchD_140003e45_caseD_8007209a:
          return "ERROR_DS_ATTRIBUTE_OWNED_BY_SAM";  // ERROR_DS_ATTRIBUTE_OWNED_BY_SAM
        case -0x7ff8df65:
switchD_140003e45_caseD_8007209b:
          return "ERROR_DS_NAME_TOO_MANY_PARTS";  // ERROR_DS_NAME_TOO_MANY_PARTS
        case -0x7ff8df64:
switchD_140003e45_caseD_8007209c:
          return "ERROR_DS_NAME_TOO_LONG";  // ERROR_DS_NAME_TOO_LONG
        case -0x7ff8df63:
switchD_140003e45_caseD_8007209d:
          return "ERROR_DS_NAME_VALUE_TOO_LONG";  // ERROR_DS_NAME_VALUE_TOO_LONG
        case -0x7ff8df62:
switchD_140003e45_caseD_8007209e:
          return "ERROR_DS_NAME_UNPARSEABLE";  // ERROR_DS_NAME_UNPARSEABLE
        case -0x7ff8df61:
switchD_140003e45_caseD_8007209f:
          return "ERROR_DS_NAME_TYPE_UNKNOWN";  // ERROR_DS_NAME_TYPE_UNKNOWN
        case -0x7ff8df60:
switchD_140003e45_caseD_800720a0:
          return "ERROR_DS_NOT_AN_OBJECT";  // ERROR_DS_NOT_AN_OBJECT
        case -0x7ff8df5f:
switchD_140003e45_caseD_800720a1:
          return "ERROR_DS_SEC_DESC_TOO_SHORT";  // ERROR_DS_SEC_DESC_TOO_SHORT
        case -0x7ff8df5e:
switchD_140003e45_caseD_800720a2:
          return "ERROR_DS_SEC_DESC_INVALID";  // ERROR_DS_SEC_DESC_INVALID
        case -0x7ff8df5d:
switchD_140003e45_caseD_800720a3:
          return "ERROR_DS_NO_DELETED_NAME";  // ERROR_DS_NO_DELETED_NAME
        case -0x7ff8df5c:
switchD_140003e45_caseD_800720a4:
          return "ERROR_DS_SUBREF_MUST_HAVE_PARENT";  // ERROR_DS_SUBREF_MUST_HAVE_PARENT
        case -0x7ff8df5b:
switchD_140003e45_caseD_800720a5:
          return "ERROR_DS_NCNAME_MUST_BE_NC";  // ERROR_DS_NCNAME_MUST_BE_NC
        case -0x7ff8df5a:
switchD_140003e45_caseD_800720a6:
          return "ERROR_DS_CANT_ADD_SYSTEM_ONLY";  // ERROR_DS_CANT_ADD_SYSTEM_ONLY
        case -0x7ff8df59:
switchD_140003e45_caseD_800720a7:
          return "ERROR_DS_CLASS_MUST_BE_CONCRETE";  // ERROR_DS_CLASS_MUST_BE_CONCRETE
        case -0x7ff8df58:
switchD_140003e45_caseD_800720a8:
          return "ERROR_DS_INVALID_DMD";  // ERROR_DS_INVALID_DMD
        case -0x7ff8df57:
switchD_140003e45_caseD_800720a9:
          return "ERROR_DS_OBJ_GUID_EXISTS";  // ERROR_DS_OBJ_GUID_EXISTS
        case -0x7ff8df56:
switchD_140003e45_caseD_800720aa:
          return "ERROR_DS_NOT_ON_BACKLINK";  // ERROR_DS_NOT_ON_BACKLINK
        case -0x7ff8df55:
switchD_140003e45_caseD_800720ab:
          return "ERROR_DS_NO_CROSSREF_FOR_NC";  // ERROR_DS_NO_CROSSREF_FOR_NC
        case -0x7ff8df54:
switchD_140003e45_caseD_800720ac:
          return "ERROR_DS_SHUTTING_DOWN";  // ERROR_DS_SHUTTING_DOWN
        case -0x7ff8df53:
switchD_140003e45_caseD_800720ad:
          return "ERROR_DS_UNKNOWN_OPERATION";  // ERROR_DS_UNKNOWN_OPERATION
        case -0x7ff8df52:
switchD_140003e45_caseD_800720ae:
          return "ERROR_DS_INVALID_ROLE_OWNER";  // ERROR_DS_INVALID_ROLE_OWNER
        case -0x7ff8df51:
switchD_140003e45_caseD_800720af:
          return "ERROR_DS_COULDNT_CONTACT_FSMO";  // ERROR_DS_COULDNT_CONTACT_FSMO
        case -0x7ff8df50:
switchD_140003e45_caseD_800720b0:
          return "ERROR_DS_CROSS_NC_DN_RENAME";  // ERROR_DS_CROSS_NC_DN_RENAME
        case -0x7ff8df4f:
switchD_140003e45_caseD_800720b1:
          return "ERROR_DS_CANT_MOD_SYSTEM_ONLY";  // ERROR_DS_CANT_MOD_SYSTEM_ONLY
        case -0x7ff8df4e:
switchD_140003e45_caseD_800720b2:
          return "ERROR_DS_REPLICATOR_ONLY";  // ERROR_DS_REPLICATOR_ONLY
        case -0x7ff8df4d:
switchD_140003e45_caseD_800720b3:
          return "ERROR_DS_OBJ_CLASS_NOT_DEFINED";  // ERROR_DS_OBJ_CLASS_NOT_DEFINED
        case -0x7ff8df4c:
switchD_140003e45_caseD_800720b4:
          return "ERROR_DS_OBJ_CLASS_NOT_SUBCLASS";  // ERROR_DS_OBJ_CLASS_NOT_SUBCLASS
        case -0x7ff8df4b:
switchD_140003e45_caseD_800720b5:
          return "ERROR_DS_NAME_REFERENCE_INVALID";  // ERROR_DS_NAME_REFERENCE_INVALID
        case -0x7ff8df4a:
switchD_140003e45_caseD_800720b6:
          return "ERROR_DS_CROSS_REF_EXISTS";  // ERROR_DS_CROSS_REF_EXISTS
        case -0x7ff8df49:
switchD_140003e45_caseD_800720b7:
          return "ERROR_DS_CANT_DEL_MASTER_CROSSREF";  // ERROR_DS_CANT_DEL_MASTER_CROSSREF
        case -0x7ff8df48:
switchD_140003e45_caseD_800720b8:
          return "ERROR_DS_SUBTREE_NOTIFY_NOT_NC_HEAD";  // ERROR_DS_SUBTREE_NOTIFY_NOT_NC_HEAD
        case -0x7ff8df47:
switchD_140003e45_caseD_800720b9:
          return "ERROR_DS_NOTIFY_FILTER_TOO_COMPLEX";  // ERROR_DS_NOTIFY_FILTER_TOO_COMPLEX
        case -0x7ff8df46:
switchD_140003e45_caseD_800720ba:
          return "ERROR_DS_DUP_RDN";  // ERROR_DS_DUP_RDN
        case -0x7ff8df45:
switchD_140003e45_caseD_800720bb:
          return "ERROR_DS_DUP_OID";  // ERROR_DS_DUP_OID
        case -0x7ff8df44:
switchD_140003e45_caseD_800720bc:
          return "ERROR_DS_DUP_MAPI_ID";  // ERROR_DS_DUP_MAPI_ID
        case -0x7ff8df43:
switchD_140003e45_caseD_800720bd:
          return "ERROR_DS_DUP_SCHEMA_ID_GUID";  // ERROR_DS_DUP_SCHEMA_ID_GUID
        case -0x7ff8df42:
switchD_140003e45_caseD_800720be:
          return "ERROR_DS_DUP_LDAP_DISPLAY_NAME";  // ERROR_DS_DUP_LDAP_DISPLAY_NAME
        case -0x7ff8df41:
switchD_140003e45_caseD_800720bf:
          return "ERROR_DS_SEMANTIC_ATT_TEST";  // ERROR_DS_SEMANTIC_ATT_TEST
        case -0x7ff8df40:
switchD_140003e45_caseD_800720c0:
          return "ERROR_DS_SYNTAX_MISMATCH";  // ERROR_DS_SYNTAX_MISMATCH
        case -0x7ff8df3f:
switchD_140003e45_caseD_800720c1:
          return "ERROR_DS_EXISTS_IN_MUST_HAVE";  // ERROR_DS_EXISTS_IN_MUST_HAVE
        case -0x7ff8df3e:
switchD_140003e45_caseD_800720c2:
          return "ERROR_DS_EXISTS_IN_MAY_HAVE";  // ERROR_DS_EXISTS_IN_MAY_HAVE
        case -0x7ff8df3d:
switchD_140003e45_caseD_800720c3:
          return "ERROR_DS_NONEXISTENT_MAY_HAVE";  // ERROR_DS_NONEXISTENT_MAY_HAVE
        case -0x7ff8df3c:
switchD_140003e45_caseD_800720c4:
          return "ERROR_DS_NONEXISTENT_MUST_HAVE";  // ERROR_DS_NONEXISTENT_MUST_HAVE
        case -0x7ff8df3b:
switchD_140003e45_caseD_800720c5:
          return "ERROR_DS_AUX_CLS_TEST_FAIL";  // ERROR_DS_AUX_CLS_TEST_FAIL
        case -0x7ff8df3a:
switchD_140003e45_caseD_800720c6:
          return "ERROR_DS_NONEXISTENT_POSS_SUP";  // ERROR_DS_NONEXISTENT_POSS_SUP
        case -0x7ff8df39:
switchD_140003e45_caseD_800720c7:
          return "ERROR_DS_SUB_CLS_TEST_FAIL";  // ERROR_DS_SUB_CLS_TEST_FAIL
        case -0x7ff8df38:
switchD_140003e45_caseD_800720c8:
          return "ERROR_DS_BAD_RDN_ATT_ID_SYNTAX";  // ERROR_DS_BAD_RDN_ATT_ID_SYNTAX
        case -0x7ff8df37:
switchD_140003e45_caseD_800720c9:
          return "ERROR_DS_EXISTS_IN_AUX_CLS";  // ERROR_DS_EXISTS_IN_AUX_CLS
        case -0x7ff8df36:
switchD_140003e45_caseD_800720ca:
          return "ERROR_DS_EXISTS_IN_SUB_CLS";  // ERROR_DS_EXISTS_IN_SUB_CLS
        case -0x7ff8df35:
switchD_140003e45_caseD_800720cb:
          return "ERROR_DS_EXISTS_IN_POSS_SUP";  // ERROR_DS_EXISTS_IN_POSS_SUP
        case -0x7ff8df34:
switchD_140003e45_caseD_800720cc:
          return "ERROR_DS_RECALCSCHEMA_FAILED";  // ERROR_DS_RECALCSCHEMA_FAILED
        case -0x7ff8df33:
switchD_140003e45_caseD_800720cd:
          return "ERROR_DS_TREE_DELETE_NOT_FINISHED";  // ERROR_DS_TREE_DELETE_NOT_FINISHED
        case -0x7ff8df32:
switchD_140003e45_caseD_800720ce:
          return "ERROR_DS_CANT_DELETE";  // ERROR_DS_CANT_DELETE
        case -0x7ff8df31:
switchD_140003e45_caseD_800720cf:
          return "ERROR_DS_ATT_SCHEMA_REQ_ID";  // ERROR_DS_ATT_SCHEMA_REQ_ID
        case -0x7ff8df30:
switchD_140003e45_caseD_800720d0:
          return "ERROR_DS_BAD_ATT_SCHEMA_SYNTAX";  // ERROR_DS_BAD_ATT_SCHEMA_SYNTAX
        case -0x7ff8df2f:
switchD_140003e45_caseD_800720d1:
          return "ERROR_DS_CANT_CACHE_ATT";  // ERROR_DS_CANT_CACHE_ATT
        case -0x7ff8df2e:
switchD_140003e45_caseD_800720d2:
          return "ERROR_DS_CANT_CACHE_CLASS";  // ERROR_DS_CANT_CACHE_CLASS
        case -0x7ff8df2d:
switchD_140003e45_caseD_800720d3:
          return "ERROR_DS_CANT_REMOVE_ATT_CACHE";  // ERROR_DS_CANT_REMOVE_ATT_CACHE
        case -0x7ff8df2c:
switchD_140003e45_caseD_800720d4:
          return "ERROR_DS_CANT_REMOVE_CLASS_CACHE";  // ERROR_DS_CANT_REMOVE_CLASS_CACHE
        case -0x7ff8df2b:
switchD_140003e45_caseD_800720d5:
          return "ERROR_DS_CANT_RETRIEVE_DN";  // ERROR_DS_CANT_RETRIEVE_DN
        case -0x7ff8df2a:
switchD_140003e45_caseD_800720d6:
          return "ERROR_DS_MISSING_SUPREF";  // ERROR_DS_MISSING_SUPREF
        case -0x7ff8df29:
switchD_140003e45_caseD_800720d7:
          return "ERROR_DS_CANT_RETRIEVE_INSTANCE";  // ERROR_DS_CANT_RETRIEVE_INSTANCE
        case -0x7ff8df28:
switchD_140003e45_caseD_800720d8:
          return "ERROR_DS_CODE_INCONSISTENCY";  // ERROR_DS_CODE_INCONSISTENCY
        case -0x7ff8df27:
switchD_140003e45_caseD_800720d9:
          return "ERROR_DS_DATABASE_ERROR";  // ERROR_DS_DATABASE_ERROR
        case -0x7ff8df26:
switchD_140003e45_caseD_800720da:
          return "ERROR_DS_GOVERNSID_MISSING";  // ERROR_DS_GOVERNSID_MISSING
        case -0x7ff8df25:
switchD_140003e45_caseD_800720db:
          return "ERROR_DS_MISSING_EXPECTED_ATT";  // ERROR_DS_MISSING_EXPECTED_ATT
        case -0x7ff8df24:
switchD_140003e45_caseD_800720dc:
          return "ERROR_DS_NCNAME_MISSING_CR_REF";  // ERROR_DS_NCNAME_MISSING_CR_REF
        case -0x7ff8df23:
switchD_140003e45_caseD_800720dd:
          return "ERROR_DS_SECURITY_CHECKING_ERROR";  // ERROR_DS_SECURITY_CHECKING_ERROR
        case -0x7ff8df22:
switchD_140003e45_caseD_800720de:
          return "ERROR_DS_SCHEMA_NOT_LOADED";  // ERROR_DS_SCHEMA_NOT_LOADED
        case -0x7ff8df21:
switchD_140003e45_caseD_800720df:
          return "ERROR_DS_SCHEMA_ALLOC_FAILED";  // ERROR_DS_SCHEMA_ALLOC_FAILED
        case -0x7ff8df20:
switchD_140003e45_caseD_800720e0:
          return "ERROR_DS_ATT_SCHEMA_REQ_SYNTAX";  // ERROR_DS_ATT_SCHEMA_REQ_SYNTAX
        case -0x7ff8df1f:
switchD_140003e45_caseD_800720e1:
          return "ERROR_DS_GCVERIFY_ERROR";  // ERROR_DS_GCVERIFY_ERROR
        case -0x7ff8df1e:
switchD_140003e45_caseD_800720e2:
          return "ERROR_DS_DRA_SCHEMA_MISMATCH";  // ERROR_DS_DRA_SCHEMA_MISMATCH
        case -0x7ff8df1d:
switchD_140003e45_caseD_800720e3:
          return "ERROR_DS_CANT_FIND_DSA_OBJ";  // ERROR_DS_CANT_FIND_DSA_OBJ
        case -0x7ff8df1c:
switchD_140003e45_caseD_800720e4:
          return "ERROR_DS_CANT_FIND_EXPECTED_NC";  // ERROR_DS_CANT_FIND_EXPECTED_NC
        case -0x7ff8df1b:
switchD_140003e45_caseD_800720e5:
          return "ERROR_DS_CANT_FIND_NC_IN_CACHE";  // ERROR_DS_CANT_FIND_NC_IN_CACHE
        case -0x7ff8df1a:
          goto switchD_140003e45_caseD_800720e6;
        case -0x7ff8df19:
switchD_140003e45_caseD_800720e7:
          return "ERROR_DS_SECURITY_ILLEGAL_MODIFY";  // ERROR_DS_SECURITY_ILLEGAL_MODIFY
        case -0x7ff8df18:
switchD_140003e45_caseD_800720e8:
          return "ERROR_DS_CANT_REPLACE_HIDDEN_REC";  // ERROR_DS_CANT_REPLACE_HIDDEN_REC
        case -0x7ff8df17:
switchD_140003e45_caseD_800720e9:
          return "ERROR_DS_BAD_HIERARCHY_FILE";  // ERROR_DS_BAD_HIERARCHY_FILE
        case -0x7ff8df16:
switchD_140003e45_caseD_800720ea:
          return "ERROR_DS_BUILD_HIERARCHY_TABLE_FAILED";  // ERROR_DS_BUILD_HIERARCHY_TABLE_FAILED
        case -0x7ff8df15:
switchD_140003e45_caseD_800720eb:
          return "ERROR_DS_CONFIG_PARAM_MISSING";  // ERROR_DS_CONFIG_PARAM_MISSING
        case -0x7ff8df14:
switchD_140003e45_caseD_800720ec:
          return "ERROR_DS_COUNTING_AB_INDICES_FAILED";  // ERROR_DS_COUNTING_AB_INDICES_FAILED
        case -0x7ff8df13:
switchD_140003e45_caseD_800720ed:
          return "ERROR_DS_HIERARCHY_TABLE_MALLOC_FAILED";  // ERROR_DS_HIERARCHY_TABLE_MALLOC_FAILED
        case -0x7ff8df12:
switchD_140003e45_caseD_800720ee:
          return "ERROR_DS_INTERNAL_FAILURE";  // ERROR_DS_INTERNAL_FAILURE
        case -0x7ff8df11:
switchD_140003e45_caseD_800720ef:
          return "ERROR_DS_UNKNOWN_ERROR";  // ERROR_DS_UNKNOWN_ERROR
        case -0x7ff8df10:
switchD_140003e45_caseD_800720f0:
          return "ERROR_DS_ROOT_REQUIRES_CLASS_TOP";  // ERROR_DS_ROOT_REQUIRES_CLASS_TOP
        case -0x7ff8df0f:
switchD_140003e45_caseD_800720f1:
          return "ERROR_DS_REFUSING_FSMO_ROLES";  // ERROR_DS_REFUSING_FSMO_ROLES
        case -0x7ff8df0e:
switchD_140003e45_caseD_800720f2:
          return "ERROR_DS_MISSING_FSMO_SETTINGS";  // ERROR_DS_MISSING_FSMO_SETTINGS
        case -0x7ff8df0d:
switchD_140003e45_caseD_800720f3:
          return "ERROR_DS_UNABLE_TO_SURRENDER_ROLES";  // ERROR_DS_UNABLE_TO_SURRENDER_ROLES
        case -0x7ff8df0c:
switchD_140003e45_caseD_800720f4:
          return "ERROR_DS_DRA_GENERIC";  // ERROR_DS_DRA_GENERIC
        case -0x7ff8df0b:
switchD_140003e45_caseD_800720f5:
          return "ERROR_DS_DRA_INVALID_PARAMETER";  // ERROR_DS_DRA_INVALID_PARAMETER
        case -0x7ff8df0a:
switchD_140003e45_caseD_800720f6:
          return "ERROR_DS_DRA_BUSY";  // ERROR_DS_DRA_BUSY
        case -0x7ff8df09:
switchD_140003e45_caseD_800720f7:
          return "ERROR_DS_DRA_BAD_DN";  // ERROR_DS_DRA_BAD_DN
        case -0x7ff8df08:
switchD_140003e45_caseD_800720f8:
          return "ERROR_DS_DRA_BAD_NC";  // ERROR_DS_DRA_BAD_NC
        case -0x7ff8df07:
switchD_140003e45_caseD_800720f9:
          return "ERROR_DS_DRA_DN_EXISTS";  // ERROR_DS_DRA_DN_EXISTS
        case -0x7ff8df06:
switchD_140003e45_caseD_800720fa:
          return "ERROR_DS_DRA_INTERNAL_ERROR";  // ERROR_DS_DRA_INTERNAL_ERROR
        case -0x7ff8df05:
switchD_140003e45_caseD_800720fb:
          return "ERROR_DS_DRA_INCONSISTENT_DIT";  // ERROR_DS_DRA_INCONSISTENT_DIT
        case -0x7ff8df04:
switchD_140003e45_caseD_800720fc:
          return "ERROR_DS_DRA_CONNECTION_FAILED";  // ERROR_DS_DRA_CONNECTION_FAILED
        case -0x7ff8df03:
switchD_140003e45_caseD_800720fd:
          return "ERROR_DS_DRA_BAD_INSTANCE_TYPE";  // ERROR_DS_DRA_BAD_INSTANCE_TYPE
        case -0x7ff8df02:
switchD_140003e45_caseD_800720fe:
          return "ERROR_DS_DRA_OUT_OF_MEM";  // ERROR_DS_DRA_OUT_OF_MEM
        case -0x7ff8df01:
switchD_140003e45_caseD_800720ff:
          return "ERROR_DS_DRA_MAIL_PROBLEM";  // ERROR_DS_DRA_MAIL_PROBLEM
        case -0x7ff8df00:
switchD_140003e45_caseD_80072100:
          return "ERROR_DS_DRA_REF_ALREADY_EXISTS";  // ERROR_DS_DRA_REF_ALREADY_EXISTS
        case -0x7ff8deff:
switchD_140003e45_caseD_80072101:
          return "ERROR_DS_DRA_REF_NOT_FOUND";  // ERROR_DS_DRA_REF_NOT_FOUND
        case -0x7ff8defe:
switchD_140003e45_caseD_80072102:
          return "ERROR_DS_DRA_OBJ_IS_REP_SOURCE";  // ERROR_DS_DRA_OBJ_IS_REP_SOURCE
        case -0x7ff8defd:
switchD_140003e45_caseD_80072103:
          return "ERROR_DS_DRA_DB_ERROR";  // ERROR_DS_DRA_DB_ERROR
        case -0x7ff8defc:
switchD_140003e45_caseD_80072104:
          return "ERROR_DS_DRA_NO_REPLICA";  // ERROR_DS_DRA_NO_REPLICA
        case -0x7ff8defb:
switchD_140003e45_caseD_80072105:
          return "ERROR_DS_DRA_ACCESS_DENIED";  // ERROR_DS_DRA_ACCESS_DENIED
        case -0x7ff8defa:
switchD_140003e45_caseD_80072106:
          return "ERROR_DS_DRA_NOT_SUPPORTED";  // ERROR_DS_DRA_NOT_SUPPORTED
        case -0x7ff8def9:
switchD_140003e45_caseD_80072107:
          return "ERROR_DS_DRA_RPC_CANCELLED";  // ERROR_DS_DRA_RPC_CANCELLED
        case -0x7ff8def8:
switchD_140003e45_caseD_80072108:
          return "ERROR_DS_DRA_SOURCE_DISABLED";  // ERROR_DS_DRA_SOURCE_DISABLED
        case -0x7ff8def7:
switchD_140003e45_caseD_80072109:
          return "ERROR_DS_DRA_SINK_DISABLED";  // ERROR_DS_DRA_SINK_DISABLED
        case -0x7ff8def6:
switchD_140003e45_caseD_8007210a:
          return "ERROR_DS_DRA_NAME_COLLISION";  // ERROR_DS_DRA_NAME_COLLISION
        case -0x7ff8def5:
switchD_140003e45_caseD_8007210b:
          return "ERROR_DS_DRA_SOURCE_REINSTALLED";  // ERROR_DS_DRA_SOURCE_REINSTALLED
        case -0x7ff8def4:
switchD_140003e45_caseD_8007210c:
          return "ERROR_DS_DRA_MISSING_PARENT";  // ERROR_DS_DRA_MISSING_PARENT
        case -0x7ff8def3:
switchD_140003e45_caseD_8007210d:
          return "ERROR_DS_DRA_PREEMPTED";  // ERROR_DS_DRA_PREEMPTED
        case -0x7ff8def2:
switchD_140003e45_caseD_8007210e:
          return "ERROR_DS_DRA_ABANDON_SYNC";  // ERROR_DS_DRA_ABANDON_SYNC
        case -0x7ff8def1:
switchD_140003e45_caseD_8007210f:
          return "ERROR_DS_DRA_SHUTDOWN";  // ERROR_DS_DRA_SHUTDOWN
        case -0x7ff8def0:
switchD_140003e45_caseD_80072110:
          return "ERROR_DS_DRA_INCOMPATIBLE_PARTIAL_SET";  // ERROR_DS_DRA_INCOMPATIBLE_PARTIAL_SET
        case -0x7ff8deef:
switchD_140003e45_caseD_80072111:
          return "ERROR_DS_DRA_SOURCE_IS_PARTIAL_REPLICA";  // ERROR_DS_DRA_SOURCE_IS_PARTIAL_REPLICA
        case -0x7ff8deee:
switchD_140003e45_caseD_80072112:
          return "ERROR_DS_DRA_EXTN_CONNECTION_FAILED";  // ERROR_DS_DRA_EXTN_CONNECTION_FAILED
        case -0x7ff8deed:
switchD_140003e45_caseD_80072113:
          return "ERROR_DS_INSTALL_SCHEMA_MISMATCH";  // ERROR_DS_INSTALL_SCHEMA_MISMATCH
        case -0x7ff8deec:
switchD_140003e45_caseD_80072114:
          return "ERROR_DS_DUP_LINK_ID";  // ERROR_DS_DUP_LINK_ID
        case -0x7ff8deeb:
switchD_140003e45_caseD_80072115:
          return "ERROR_DS_NAME_ERROR_RESOLVING";  // ERROR_DS_NAME_ERROR_RESOLVING
        case -0x7ff8deea:
switchD_140003e45_caseD_80072116:
          return "ERROR_DS_NAME_ERROR_NOT_FOUND";  // ERROR_DS_NAME_ERROR_NOT_FOUND
        case -0x7ff8dee9:
switchD_140003e45_caseD_80072117:
          return "ERROR_DS_NAME_ERROR_NOT_UNIQUE";  // ERROR_DS_NAME_ERROR_NOT_UNIQUE
        case -0x7ff8dee8:
switchD_140003e45_caseD_80072118:
          return "ERROR_DS_NAME_ERROR_NO_MAPPING";  // ERROR_DS_NAME_ERROR_NO_MAPPING
        case -0x7ff8dee7:
switchD_140003e45_caseD_80072119:
          return "ERROR_DS_NAME_ERROR_DOMAIN_ONLY";  // ERROR_DS_NAME_ERROR_DOMAIN_ONLY
        case -0x7ff8dee6:
switchD_140003e45_caseD_8007211a:
          return "ERROR_DS_NAME_ERROR_NO_SYNTACTICAL_MAPPING";  // ERROR_DS_NAME_ERROR_NO_SYNTACTICAL_MAPPING
        case -0x7ff8dee5:
switchD_140003e45_caseD_8007211b:
          return "ERROR_DS_CONSTRUCTED_ATT_MOD";  // ERROR_DS_CONSTRUCTED_ATT_MOD
        case -0x7ff8dee4:
switchD_140003e45_caseD_8007211c:
          return "ERROR_DS_WRONG_OM_OBJ_CLASS";  // ERROR_DS_WRONG_OM_OBJ_CLASS
        case -0x7ff8dee3:
switchD_140003e45_caseD_8007211d:
          return "ERROR_DS_DRA_REPL_PENDING";  // ERROR_DS_DRA_REPL_PENDING
        case -0x7ff8dee2:
switchD_140003e45_caseD_8007211e:
          return "ERROR_DS_DS_REQUIRED";  // ERROR_DS_DS_REQUIRED
        case -0x7ff8dee1:
switchD_140003e45_caseD_8007211f:
          return "ERROR_DS_INVALID_LDAP_DISPLAY_NAME";  // ERROR_DS_INVALID_LDAP_DISPLAY_NAME
        case -0x7ff8dee0:
switchD_140003e45_caseD_80072120:
          return "ERROR_DS_NON_BASE_SEARCH";  // ERROR_DS_NON_BASE_SEARCH
        case -0x7ff8dedf:
switchD_140003e45_caseD_80072121:
          return "ERROR_DS_CANT_RETRIEVE_ATTS";  // ERROR_DS_CANT_RETRIEVE_ATTS
        case -0x7ff8dede:
switchD_140003e45_caseD_80072122:
          return "ERROR_DS_BACKLINK_WITHOUT_LINK";  // ERROR_DS_BACKLINK_WITHOUT_LINK
        case -0x7ff8dedd:
switchD_140003e45_caseD_80072123:
          return "ERROR_DS_EPOCH_MISMATCH";  // ERROR_DS_EPOCH_MISMATCH
        case -0x7ff8dedc:
switchD_140003e45_caseD_80072124:
          return "ERROR_DS_SRC_NAME_MISMATCH";  // ERROR_DS_SRC_NAME_MISMATCH
        case -0x7ff8dedb:
switchD_140003e45_caseD_80072125:
          return "ERROR_DS_SRC_AND_DST_NC_IDENTICAL";  // ERROR_DS_SRC_AND_DST_NC_IDENTICAL
        case -0x7ff8deda:
switchD_140003e45_caseD_80072126:
          return "ERROR_DS_DST_NC_MISMATCH";  // ERROR_DS_DST_NC_MISMATCH
        case -0x7ff8ded9:
switchD_140003e45_caseD_80072127:
          return "ERROR_DS_NOT_AUTHORITIVE_FOR_DST_NC";  // ERROR_DS_NOT_AUTHORITIVE_FOR_DST_NC
        case -0x7ff8ded8:
switchD_140003e45_caseD_80072128:
          return "ERROR_DS_SRC_GUID_MISMATCH";  // ERROR_DS_SRC_GUID_MISMATCH
        case -0x7ff8ded7:
switchD_140003e45_caseD_80072129:
          return "ERROR_DS_CANT_MOVE_DELETED_OBJECT";  // ERROR_DS_CANT_MOVE_DELETED_OBJECT
        case -0x7ff8ded6:
switchD_140003e45_caseD_8007212a:
          return "ERROR_DS_PDC_OPERATION_IN_PROGRESS";  // ERROR_DS_PDC_OPERATION_IN_PROGRESS
        case -0x7ff8ded5:
switchD_140003e45_caseD_8007212b:
          return "ERROR_DS_CROSS_DOMAIN_CLEANUP_REQD";  // ERROR_DS_CROSS_DOMAIN_CLEANUP_REQD
        case -0x7ff8ded4:
switchD_140003e45_caseD_8007212c:
          return "ERROR_DS_ILLEGAL_XDOM_MOVE_OPERATION";  // ERROR_DS_ILLEGAL_XDOM_MOVE_OPERATION
        case -0x7ff8ded3:
switchD_140003e45_caseD_8007212d:
          return "ERROR_DS_CANT_WITH_ACCT_GROUP_MEMBERSHPS";  // ERROR_DS_CANT_WITH_ACCT_GROUP_MEMBERSHPS
        case -0x7ff8ded2:
switchD_140003e45_caseD_8007212e:
          return "ERROR_DS_NC_MUST_HAVE_NC_PARENT";  // ERROR_DS_NC_MUST_HAVE_NC_PARENT
        case -0x7ff8ded1:
switchD_140003e45_caseD_8007212f:
          return "ERROR_DS_CR_IMPOSSIBLE_TO_VALIDATE";  // ERROR_DS_CR_IMPOSSIBLE_TO_VALIDATE
        case -0x7ff8ded0:
switchD_140003e45_caseD_80072130:
          return "ERROR_DS_DST_DOMAIN_NOT_NATIVE";  // ERROR_DS_DST_DOMAIN_NOT_NATIVE
        case -0x7ff8decf:
switchD_140003e45_caseD_80072131:
          return "ERROR_DS_MISSING_INFRASTRUCTURE_CONTAINER";  // ERROR_DS_MISSING_INFRASTRUCTURE_CONTAINER
        case -0x7ff8dece:
switchD_140003e45_caseD_80072132:
          return "ERROR_DS_CANT_MOVE_ACCOUNT_GROUP";  // ERROR_DS_CANT_MOVE_ACCOUNT_GROUP
        case -0x7ff8decd:
switchD_140003e45_caseD_80072133:
          return "ERROR_DS_CANT_MOVE_RESOURCE_GROUP";  // ERROR_DS_CANT_MOVE_RESOURCE_GROUP
        case -0x7ff8decc:
switchD_140003e45_caseD_80072134:
          return "ERROR_DS_INVALID_SEARCH_FLAG";  // ERROR_DS_INVALID_SEARCH_FLAG
        case -0x7ff8decb:
switchD_140003e45_caseD_80072135:
          return "ERROR_DS_NO_TREE_DELETE_ABOVE_NC";  // ERROR_DS_NO_TREE_DELETE_ABOVE_NC
        case -0x7ff8deca:
switchD_140003e45_caseD_80072136:
          return "ERROR_DS_COULDNT_LOCK_TREE_FOR_DELETE";  // ERROR_DS_COULDNT_LOCK_TREE_FOR_DELETE
        case -0x7ff8dec9:
switchD_140003e45_caseD_80072137:
          return "ERROR_DS_COULDNT_IDENTIFY_OBJECTS_FOR_TREE_DELETE";  // ERROR_DS_COULDNT_IDENTIFY_OBJECTS_FOR_TREE_DELETE
        case -0x7ff8dec8:
switchD_140003e45_caseD_80072138:
          return "ERROR_DS_SAM_INIT_FAILURE";  // ERROR_DS_SAM_INIT_FAILURE
        case -0x7ff8dec7:
switchD_140003e45_caseD_80072139:
          return "ERROR_DS_SENSITIVE_GROUP_VIOLATION";  // ERROR_DS_SENSITIVE_GROUP_VIOLATION
        case -0x7ff8dec6:
switchD_140003e45_caseD_8007213a:
          return "ERROR_DS_CANT_MOD_PRIMARYGROUPID";  // ERROR_DS_CANT_MOD_PRIMARYGROUPID
        case -0x7ff8dec5:
switchD_140003e45_caseD_8007213b:
          return "ERROR_DS_ILLEGAL_BASE_SCHEMA_MOD";  // ERROR_DS_ILLEGAL_BASE_SCHEMA_MOD
        case -0x7ff8dec4:
switchD_140003e45_caseD_8007213c:
          return "ERROR_DS_NONSAFE_SCHEMA_CHANGE";  // ERROR_DS_NONSAFE_SCHEMA_CHANGE
        case -0x7ff8dec3:
switchD_140003e45_caseD_8007213d:
          return "ERROR_DS_SCHEMA_UPDATE_DISALLOWED";  // ERROR_DS_SCHEMA_UPDATE_DISALLOWED
        case -0x7ff8dec2:
switchD_140003e45_caseD_8007213e:
          return "ERROR_DS_CANT_CREATE_UNDER_SCHEMA";  // ERROR_DS_CANT_CREATE_UNDER_SCHEMA
        case -0x7ff8dec1:
switchD_140003e45_caseD_8007213f:
          return "ERROR_DS_INSTALL_NO_SRC_SCH_VERSION";  // ERROR_DS_INSTALL_NO_SRC_SCH_VERSION
        case -0x7ff8dec0:
switchD_140003e45_caseD_80072140:
          return "ERROR_DS_INSTALL_NO_SCH_VERSION_IN_INIFILE";  // ERROR_DS_INSTALL_NO_SCH_VERSION_IN_INIFILE
        case -0x7ff8debf:
switchD_140003e45_caseD_80072141:
          return "ERROR_DS_INVALID_GROUP_TYPE";  // ERROR_DS_INVALID_GROUP_TYPE
        case -0x7ff8debe:
switchD_140003e45_caseD_80072142:
          return "ERROR_DS_NO_NEST_GLOBALGROUP_IN_MIXEDDOMAIN";  // ERROR_DS_NO_NEST_GLOBALGROUP_IN_MIXEDDOMAIN
        case -0x7ff8debd:
switchD_140003e45_caseD_80072143:
          return "ERROR_DS_NO_NEST_LOCALGROUP_IN_MIXEDDOMAIN";  // ERROR_DS_NO_NEST_LOCALGROUP_IN_MIXEDDOMAIN
        case -0x7ff8debc:
switchD_140003e45_caseD_80072144:
          return "ERROR_DS_GLOBAL_CANT_HAVE_LOCAL_MEMBER";  // ERROR_DS_GLOBAL_CANT_HAVE_LOCAL_MEMBER
        case -0x7ff8debb:
switchD_140003e45_caseD_80072145:
          return "ERROR_DS_GLOBAL_CANT_HAVE_UNIVERSAL_MEMBER";  // ERROR_DS_GLOBAL_CANT_HAVE_UNIVERSAL_MEMBER
        case -0x7ff8deba:
switchD_140003e45_caseD_80072146:
          return "ERROR_DS_UNIVERSAL_CANT_HAVE_LOCAL_MEMBER";  // ERROR_DS_UNIVERSAL_CANT_HAVE_LOCAL_MEMBER
        case -0x7ff8deb9:
switchD_140003e45_caseD_80072147:
          return "ERROR_DS_GLOBAL_CANT_HAVE_CROSSDOMAIN_MEMBER";  // ERROR_DS_GLOBAL_CANT_HAVE_CROSSDOMAIN_MEMBER
        case -0x7ff8deb8:
switchD_140003e45_caseD_80072148:
          return "ERROR_DS_LOCAL_CANT_HAVE_CROSSDOMAIN_LOCAL_MEMBER";  // ERROR_DS_LOCAL_CANT_HAVE_CROSSDOMAIN_LOCAL_MEMBER
        case -0x7ff8deb7:
switchD_140003e45_caseD_80072149:
          return "ERROR_DS_HAVE_PRIMARY_MEMBERS";  // ERROR_DS_HAVE_PRIMARY_MEMBERS
        case -0x7ff8deb6:
switchD_140003e45_caseD_8007214a:
          return "ERROR_DS_STRING_SD_CONVERSION_FAILED";  // ERROR_DS_STRING_SD_CONVERSION_FAILED
        case -0x7ff8deb5:
switchD_140003e45_caseD_8007214b:
          return "ERROR_DS_NAMING_MASTER_GC";  // ERROR_DS_NAMING_MASTER_GC
        case -0x7ff8deb4:
switchD_140003e45_caseD_8007214c:
          return "ERROR_DS_DNS_LOOKUP_FAILURE";  // ERROR_DS_DNS_LOOKUP_FAILURE
        case -0x7ff8deb3:
switchD_140003e45_caseD_8007214d:
          return "ERROR_DS_COULDNT_UPDATE_SPNS";  // ERROR_DS_COULDNT_UPDATE_SPNS
        case -0x7ff8deb2:
switchD_140003e45_caseD_8007214e:
          return "ERROR_DS_CANT_RETRIEVE_SD";  // ERROR_DS_CANT_RETRIEVE_SD
        case -0x7ff8deb1:
switchD_140003e45_caseD_8007214f:
          return "ERROR_DS_KEY_NOT_UNIQUE";  // ERROR_DS_KEY_NOT_UNIQUE
        case -0x7ff8deb0:
switchD_140003e45_caseD_80072150:
          return "ERROR_DS_WRONG_LINKED_ATT_SYNTAX";  // ERROR_DS_WRONG_LINKED_ATT_SYNTAX
        case -0x7ff8deaf:
switchD_140003e45_caseD_80072151:
          return "ERROR_DS_SAM_NEED_BOOTKEY_PASSWORD";  // ERROR_DS_SAM_NEED_BOOTKEY_PASSWORD
        case -0x7ff8deae:
switchD_140003e45_caseD_80072152:
          return "ERROR_DS_SAM_NEED_BOOTKEY_FLOPPY";  // ERROR_DS_SAM_NEED_BOOTKEY_FLOPPY
        case -0x7ff8dead:
switchD_140003e45_caseD_80072153:
          return "ERROR_DS_CANT_START";  // ERROR_DS_CANT_START
        case -0x7ff8deac:
switchD_140003e45_caseD_80072154:
          return "ERROR_DS_INIT_FAILURE";  // ERROR_DS_INIT_FAILURE
        case -0x7ff8deab:
switchD_140003e45_caseD_80072155:
          return "ERROR_DS_NO_PKT_PRIVACY_ON_CONNECTION";  // ERROR_DS_NO_PKT_PRIVACY_ON_CONNECTION
        case -0x7ff8deaa:
switchD_140003e45_caseD_80072156:
          return "ERROR_DS_SOURCE_DOMAIN_IN_FOREST";  // ERROR_DS_SOURCE_DOMAIN_IN_FOREST
        case -0x7ff8dea9:
switchD_140003e45_caseD_80072157:
          return "ERROR_DS_DESTINATION_DOMAIN_NOT_IN_FOREST";  // ERROR_DS_DESTINATION_DOMAIN_NOT_IN_FOREST
        case -0x7ff8dea8:
switchD_140003e45_caseD_80072158:
          return "ERROR_DS_DESTINATION_AUDITING_NOT_ENABLED";  // ERROR_DS_DESTINATION_AUDITING_NOT_ENABLED
        case -0x7ff8dea7:
switchD_140003e45_caseD_80072159:
          return "ERROR_DS_CANT_FIND_DC_FOR_SRC_DOMAIN";  // ERROR_DS_CANT_FIND_DC_FOR_SRC_DOMAIN
        case -0x7ff8dea6:
switchD_140003e45_caseD_8007215a:
          return "ERROR_DS_SRC_OBJ_NOT_GROUP_OR_USER";  // ERROR_DS_SRC_OBJ_NOT_GROUP_OR_USER
        case -0x7ff8dea5:
switchD_140003e45_caseD_8007215b:
          return "ERROR_DS_SRC_SID_EXISTS_IN_FOREST";  // ERROR_DS_SRC_SID_EXISTS_IN_FOREST
        case -0x7ff8dea4:
switchD_140003e45_caseD_8007215c:
          return "ERROR_DS_SRC_AND_DST_OBJECT_CLASS_MISMATCH";  // ERROR_DS_SRC_AND_DST_OBJECT_CLASS_MISMATCH
        case -0x7ff8dea3:
switchD_140003e45_caseD_8007215d:
          return "ERROR_SAM_INIT_FAILURE";  // ERROR_SAM_INIT_FAILURE
        case -0x7ff8dea2:
switchD_140003e45_caseD_8007215e:
          return "ERROR_DS_DRA_SCHEMA_INFO_SHIP";  // ERROR_DS_DRA_SCHEMA_INFO_SHIP
        case -0x7ff8dea1:
switchD_140003e45_caseD_8007215f:
          return "ERROR_DS_DRA_SCHEMA_CONFLICT";  // ERROR_DS_DRA_SCHEMA_CONFLICT
        case -0x7ff8dea0:
switchD_140003e45_caseD_80072160:
          return "ERROR_DS_DRA_EARLIER_SCHEMA_CONFLICT";  // ERROR_DS_DRA_EARLIER_SCHEMA_CONFLICT
        case -0x7ff8de9f:
switchD_140003e45_caseD_80072161:
          return "ERROR_DS_DRA_OBJ_NC_MISMATCH";  // ERROR_DS_DRA_OBJ_NC_MISMATCH
        case -0x7ff8de9e:
switchD_140003e45_caseD_80072162:
          return "ERROR_DS_NC_STILL_HAS_DSAS";  // ERROR_DS_NC_STILL_HAS_DSAS
        case -0x7ff8de9d:
switchD_140003e45_caseD_80072163:
          return "ERROR_DS_GC_REQUIRED";  // ERROR_DS_GC_REQUIRED
        case -0x7ff8de9c:
switchD_140003e45_caseD_80072164:
          return "ERROR_DS_LOCAL_MEMBER_OF_LOCAL_ONLY";  // ERROR_DS_LOCAL_MEMBER_OF_LOCAL_ONLY
        case -0x7ff8de9b:
switchD_140003e45_caseD_80072165:
          return "ERROR_DS_NO_FPO_IN_UNIVERSAL_GROUPS";  // ERROR_DS_NO_FPO_IN_UNIVERSAL_GROUPS
        case -0x7ff8de9a:
switchD_140003e45_caseD_80072166:
          return "ERROR_DS_CANT_ADD_TO_GC";  // ERROR_DS_CANT_ADD_TO_GC
        case -0x7ff8de99:
switchD_140003e45_caseD_80072167:
          return "ERROR_DS_NO_CHECKPOINT_WITH_PDC";  // ERROR_DS_NO_CHECKPOINT_WITH_PDC
        case -0x7ff8de98:
switchD_140003e45_caseD_80072168:
          return "ERROR_DS_SOURCE_AUDITING_NOT_ENABLED";  // ERROR_DS_SOURCE_AUDITING_NOT_ENABLED
        case -0x7ff8de97:
switchD_140003e45_caseD_80072169:
          return "ERROR_DS_CANT_CREATE_IN_NONDOMAIN_NC";  // ERROR_DS_CANT_CREATE_IN_NONDOMAIN_NC
        case -0x7ff8de96:
switchD_140003e45_caseD_8007216a:
          return "ERROR_DS_INVALID_NAME_FOR_SPN";  // ERROR_DS_INVALID_NAME_FOR_SPN
        case -0x7ff8de95:
switchD_140003e45_caseD_8007216b:
          return "ERROR_DS_FILTER_USES_CONTRUCTED_ATTRS";  // ERROR_DS_FILTER_USES_CONTRUCTED_ATTRS
        case -0x7ff8de94:
switchD_140003e45_caseD_8007216c:
          return "ERROR_DS_UNICODEPWD_NOT_IN_QUOTES";  // ERROR_DS_UNICODEPWD_NOT_IN_QUOTES
        case -0x7ff8de93:
switchD_140003e45_caseD_8007216d:
          return "ERROR_DS_MACHINE_ACCOUNT_QUOTA_EXCEEDED";  // ERROR_DS_MACHINE_ACCOUNT_QUOTA_EXCEEDED
        case -0x7ff8de92:
switchD_140003e45_caseD_8007216e:
          return "ERROR_DS_MUST_BE_RUN_ON_DST_DC";  // ERROR_DS_MUST_BE_RUN_ON_DST_DC
        case -0x7ff8de91:
switchD_140003e45_caseD_8007216f:
          return "ERROR_DS_SRC_DC_MUST_BE_SP4_OR_GREATER";  // ERROR_DS_SRC_DC_MUST_BE_SP4_OR_GREATER
        case -0x7ff8de90:
switchD_140003e45_caseD_80072170:
          return "ERROR_DS_CANT_TREE_DELETE_CRITICAL_OBJ";  // ERROR_DS_CANT_TREE_DELETE_CRITICAL_OBJ
        case -0x7ff8de8f:
switchD_140003e45_caseD_80072171:
          return "ERROR_DS_INIT_FAILURE_CONSOLE";  // ERROR_DS_INIT_FAILURE_CONSOLE
        case -0x7ff8de8e:
switchD_140003e45_caseD_80072172:
          return "ERROR_DS_SAM_INIT_FAILURE_CONSOLE";  // ERROR_DS_SAM_INIT_FAILURE_CONSOLE
        case -0x7ff8de8d:
switchD_140003e45_caseD_80072173:
          return "ERROR_DS_FOREST_VERSION_TOO_HIGH";  // ERROR_DS_FOREST_VERSION_TOO_HIGH
        case -0x7ff8de8c:
switchD_140003e45_caseD_80072174:
          return "ERROR_DS_DOMAIN_VERSION_TOO_HIGH";  // ERROR_DS_DOMAIN_VERSION_TOO_HIGH
        case -0x7ff8de8b:
switchD_140003e45_caseD_80072175:
          return "ERROR_DS_FOREST_VERSION_TOO_LOW";  // ERROR_DS_FOREST_VERSION_TOO_LOW
        case -0x7ff8de8a:
switchD_140003e45_caseD_80072176:
          return "ERROR_DS_DOMAIN_VERSION_TOO_LOW";  // ERROR_DS_DOMAIN_VERSION_TOO_LOW
        case -0x7ff8de89:
switchD_140003e45_caseD_80072177:
          return "ERROR_DS_INCOMPATIBLE_VERSION";  // ERROR_DS_INCOMPATIBLE_VERSION
        case -0x7ff8de88:
switchD_140003e45_caseD_80072178:
          return "ERROR_DS_LOW_DSA_VERSION";  // ERROR_DS_LOW_DSA_VERSION
        case -0x7ff8de87:
switchD_140003e45_caseD_80072179:
          return "ERROR_DS_NO_BEHAVIOR_VERSION_IN_MIXEDDOMAIN";  // ERROR_DS_NO_BEHAVIOR_VERSION_IN_MIXEDDOMAIN
        case -0x7ff8de86:
switchD_140003e45_caseD_8007217a:
          return "ERROR_DS_NOT_SUPPORTED_SORT_ORDER";  // ERROR_DS_NOT_SUPPORTED_SORT_ORDER
        case -0x7ff8de85:
switchD_140003e45_caseD_8007217b:
          return "ERROR_DS_NAME_NOT_UNIQUE";  // ERROR_DS_NAME_NOT_UNIQUE
        case -0x7ff8de84:
switchD_140003e45_caseD_8007217c:
          return "ERROR_DS_MACHINE_ACCOUNT_CREATED_PRENT4";  // ERROR_DS_MACHINE_ACCOUNT_CREATED_PRENT4
        case -0x7ff8de83:
switchD_140003e45_caseD_8007217d:
          return "ERROR_DS_OUT_OF_VERSION_STORE";  // ERROR_DS_OUT_OF_VERSION_STORE
        case -0x7ff8de82:
switchD_140003e45_caseD_8007217e:
          return "ERROR_DS_INCOMPATIBLE_CONTROLS_USED";  // ERROR_DS_INCOMPATIBLE_CONTROLS_USED
        case -0x7ff8de81:
switchD_140003e45_caseD_8007217f:
          return "ERROR_DS_NO_REF_DOMAIN";  // ERROR_DS_NO_REF_DOMAIN
        case -0x7ff8de80:
switchD_140003e45_caseD_80072180:
          return "ERROR_DS_RESERVED_LINK_ID";  // ERROR_DS_RESERVED_LINK_ID
        case -0x7ff8de7f:
switchD_140003e45_caseD_80072181:
          return "ERROR_DS_LINK_ID_NOT_AVAILABLE";  // ERROR_DS_LINK_ID_NOT_AVAILABLE
        case -0x7ff8de7e:
switchD_140003e45_caseD_80072182:
          return "ERROR_DS_AG_CANT_HAVE_UNIVERSAL_MEMBER";  // ERROR_DS_AG_CANT_HAVE_UNIVERSAL_MEMBER
        case -0x7ff8de7d:
switchD_140003e45_caseD_80072183:
          return "ERROR_DS_MODIFYDN_DISALLOWED_BY_INSTANCE_TYPE";  // ERROR_DS_MODIFYDN_DISALLOWED_BY_INSTANCE_TYPE
        case -0x7ff8de7c:
switchD_140003e45_caseD_80072184:
          return "ERROR_DS_NO_OBJECT_MOVE_IN_SCHEMA_NC";  // ERROR_DS_NO_OBJECT_MOVE_IN_SCHEMA_NC
        case -0x7ff8de7b:
switchD_140003e45_caseD_80072185:
          return "ERROR_DS_MODIFYDN_DISALLOWED_BY_FLAG";  // ERROR_DS_MODIFYDN_DISALLOWED_BY_FLAG
        case -0x7ff8de7a:
switchD_140003e45_caseD_80072186:
          return "ERROR_DS_MODIFYDN_WRONG_GRANDPARENT";  // ERROR_DS_MODIFYDN_WRONG_GRANDPARENT
        case -0x7ff8de79:
switchD_140003e45_caseD_80072187:
          return "ERROR_DS_NAME_ERROR_TRUST_REFERRAL";  // ERROR_DS_NAME_ERROR_TRUST_REFERRAL
        case -0x7ff8de78:
switchD_140003e45_caseD_80072188:
          return "ERROR_NOT_SUPPORTED_ON_STANDARD_SERVER";  // ERROR_NOT_SUPPORTED_ON_STANDARD_SERVER
        case -0x7ff8de77:
switchD_140003e45_caseD_80072189:
          return "ERROR_DS_CANT_ACCESS_REMOTE_PART_OF_AD";  // ERROR_DS_CANT_ACCESS_REMOTE_PART_OF_AD
        }
      }
    }
    else if (error_code < -0x7ff8dcd7) {
      if (error_code == -0x7ff8dcd8) {
LAB_14000b8b7:
        return "DNS_ERROR_RESPONSE_CODES_BASE";  // DNS_ERROR_RESPONSE_CODES_BASE
      }
      switch(error_code) {
      case -0x7ff8de75:
switchD_140003e79_caseD_8007218b:
        return "ERROR_DS_THREAD_LIMIT_EXCEEDED";  // ERROR_DS_THREAD_LIMIT_EXCEEDED
      case -0x7ff8de74:
switchD_140003e79_caseD_8007218c:
        return "ERROR_DS_NOT_CLOSEST";  // ERROR_DS_NOT_CLOSEST
      case -0x7ff8de73:
switchD_140003e79_caseD_8007218d:
        return "ERROR_DS_CANT_DERIVE_SPN_WITHOUT_SERVER_REF";  // ERROR_DS_CANT_DERIVE_SPN_WITHOUT_SERVER_REF
      case -0x7ff8de72:
switchD_140003e79_caseD_8007218e:
        return "ERROR_DS_SINGLE_USER_MODE_FAILED";  // ERROR_DS_SINGLE_USER_MODE_FAILED
      case -0x7ff8de71:
switchD_140003e79_caseD_8007218f:
        return "ERROR_DS_NTDSCRIPT_SYNTAX_ERROR";  // ERROR_DS_NTDSCRIPT_SYNTAX_ERROR
      case -0x7ff8de70:
switchD_140003e79_caseD_80072190:
        return "ERROR_DS_NTDSCRIPT_PROCESS_ERROR";  // ERROR_DS_NTDSCRIPT_PROCESS_ERROR
      case -0x7ff8de6f:
switchD_140003e79_caseD_80072191:
        return "ERROR_DS_DIFFERENT_REPL_EPOCHS";  // ERROR_DS_DIFFERENT_REPL_EPOCHS
      case -0x7ff8de6e:
switchD_140003e79_caseD_80072192:
        return "ERROR_DS_DRS_EXTENSIONS_CHANGED";  // ERROR_DS_DRS_EXTENSIONS_CHANGED
      case -0x7ff8de6d:
switchD_140003e79_caseD_80072193:
        return "ERROR_DS_REPLICA_SET_CHANGE_NOT_ALLOWED_ON_DISABLED_CR";  // ERROR_DS_REPLICA_SET_CHANGE_NOT_ALLOWED_ON_DISABLED_CR
      case -0x7ff8de6c:
switchD_140003e79_caseD_80072194:
        return "ERROR_DS_NO_MSDS_INTID";  // ERROR_DS_NO_MSDS_INTID
      case -0x7ff8de6b:
switchD_140003e79_caseD_80072195:
        return "ERROR_DS_DUP_MSDS_INTID";  // ERROR_DS_DUP_MSDS_INTID
      case -0x7ff8de6a:
switchD_140003e79_caseD_80072196:
        return "ERROR_DS_EXISTS_IN_RDNATTID";  // ERROR_DS_EXISTS_IN_RDNATTID
      case -0x7ff8de69:
switchD_140003e79_caseD_80072197:
        return "ERROR_DS_AUTHORIZATION_FAILED";  // ERROR_DS_AUTHORIZATION_FAILED
      case -0x7ff8de68:
switchD_140003e79_caseD_80072198:
        return "ERROR_DS_INVALID_SCRIPT";  // ERROR_DS_INVALID_SCRIPT
      case -0x7ff8de67:
switchD_140003e79_caseD_80072199:
        return "ERROR_DS_REMOTE_CROSSREF_OP_FAILED";  // ERROR_DS_REMOTE_CROSSREF_OP_FAILED
      }
    }
    else if (error_code < -0x7ff8dae3) {
      if (error_code == -0x7ff8dae4) {
LAB_14000b98f:
        return "DNS_ERROR_PACKET_FMT_BASE";  // DNS_ERROR_PACKET_FMT_BASE
      }
      switch(error_code) {
      case -0x7ff8dcd7:
switchD_140003ead_caseD_80072329:
        return "DNS_ERROR_RCODE_FORMAT_ERROR";  // DNS_ERROR_RCODE_FORMAT_ERROR
      case -0x7ff8dcd6:
switchD_140003ead_caseD_8007232a:
        return "DNS_ERROR_RCODE_SERVER_FAILURE";  // DNS_ERROR_RCODE_SERVER_FAILURE
      case -0x7ff8dcd5:
switchD_140003ead_caseD_8007232b:
        return "DNS_ERROR_RCODE_NAME_ERROR";  // DNS_ERROR_RCODE_NAME_ERROR
      case -0x7ff8dcd4:
switchD_140003ead_caseD_8007232c:
        return "DNS_ERROR_RCODE_NOT_IMPLEMENTED";  // DNS_ERROR_RCODE_NOT_IMPLEMENTED
      case -0x7ff8dcd3:
switchD_140003ead_caseD_8007232d:
        return "DNS_ERROR_RCODE_REFUSED";  // DNS_ERROR_RCODE_REFUSED
      case -0x7ff8dcd2:
switchD_140003ead_caseD_8007232e:
        return "DNS_ERROR_RCODE_YXDOMAIN";  // DNS_ERROR_RCODE_YXDOMAIN
      case -0x7ff8dcd1:
switchD_140003ead_caseD_8007232f:
        return "DNS_ERROR_RCODE_YXRRSET";  // DNS_ERROR_RCODE_YXRRSET
      case -0x7ff8dcd0:
switchD_140003ead_caseD_80072330:
        return "DNS_ERROR_RCODE_NXRRSET";  // DNS_ERROR_RCODE_NXRRSET
      case -0x7ff8dccf:
switchD_140003ead_caseD_80072331:
        return "DNS_ERROR_RCODE_NOTAUTH";  // DNS_ERROR_RCODE_NOTAUTH
      case -0x7ff8dcce:
switchD_140003ead_caseD_80072332:
        return "DNS_ERROR_RCODE_NOTZONE";  // DNS_ERROR_RCODE_NOTZONE
      case -0x7ff8dcc8:
switchD_140003ead_caseD_80072338:
        return "DNS_ERROR_RCODE_BADSIG";  // DNS_ERROR_RCODE_BADSIG
      case -0x7ff8dcc7:
switchD_140003ead_caseD_80072339:
        return "DNS_ERROR_RCODE_BADKEY";  // DNS_ERROR_RCODE_BADKEY
      case -0x7ff8dcc6:
switchD_140003ead_caseD_8007233a:
        return "DNS_ERROR_RCODE_BADTIME";  // DNS_ERROR_RCODE_BADTIME
      }
    }
    else if (error_code < -0x7ff8c93e) {
      if (error_code == -0x7ff8c93f) {
switchD_14000c813_caseD_36c1:
        return "ERROR_SXS_INVALID_ASSEMBLY_IDENTITY_ATTRIBUTE";  // ERROR_SXS_INVALID_ASSEMBLY_IDENTITY_ATTRIBUTE
      }
      if (error_code < -0x7ff8d4fd) {
        if (error_code == -0x7ff8d4fe) {
LAB_14000c1ba:
          return "WSA_QOS_ADMISSION_FAILURE";  // WSA_QOS_ADMISSION_FAILURE
        }
        if (error_code < -0x7ff8d953) {
          if (error_code == -0x7ff8d954) {
LAB_14000be2f:
            return "DNS_ERROR_DP_BASE";  // DNS_ERROR_DP_BASE
          }
          if (error_code < -0x7ff8da6a) {
            if (error_code == -0x7ff8da6b) {
LAB_14000bbef:
              return "DNS_ERROR_ZONE_IS_SHUTDOWN";  // DNS_ERROR_ZONE_IS_SHUTDOWN
            }
            if (error_code < -0x7ff8da7c) {
              if (error_code == -0x7ff8da7d) {
LAB_14000bb2a:
                return "DNS_ERROR_INVALID_ZONE_OPERATION";  // DNS_ERROR_INVALID_ZONE_OPERATION
              }
              if (error_code < -0x7ff8daad) {
                if (error_code == -0x7ff8daae) {
LAB_14000bac1:
                  return "DNS_ERROR_TRY_AGAIN_LATER";  // DNS_ERROR_TRY_AGAIN_LATER
                }
                if (error_code == -0x7ff8dae3) {
LAB_14000ba5b:
                  return "DNS_INFO_NO_RECORDS";  // DNS_INFO_NO_RECORDS
                }
                if (error_code == -0x7ff8dae2) {
LAB_14000ba53:
                  return "DNS_ERROR_BAD_PACKET";  // DNS_ERROR_BAD_PACKET
                }
                if (error_code == -0x7ff8dae1) {
LAB_14000ba4b:
                  return "DNS_ERROR_NO_PACKET";  // DNS_ERROR_NO_PACKET
                }
                if (error_code == -0x7ff8dae0) {
LAB_14000ba43:
                  return "DNS_ERROR_RCODE";  // DNS_ERROR_RCODE
                }
                if (error_code == -0x7ff8dadf) {
LAB_14000ba3b:
                  return "DNS_ERROR_UNSECURE_PACKET";  // DNS_ERROR_UNSECURE_PACKET
                }
                if (error_code == -0x7ff8dab2) {
LAB_14000ba33:
                  return "DNS_ERROR_GENERAL_API_BASE";  // DNS_ERROR_GENERAL_API_BASE
                }
                if (error_code == -0x7ff8dab1) {
LAB_14000ba2b:
                  return "DNS_ERROR_INVALID_TYPE";  // DNS_ERROR_INVALID_TYPE
                }
                if (error_code == -0x7ff8dab0) goto LAB_14000ba63;
                if (error_code == -0x7ff8daaf) goto LAB_140003f89;
              }
              else {
                if (error_code == -0x7ff8daad) {
LAB_14000bab9:
                  return "DNS_ERROR_NOT_UNIQUE";  // DNS_ERROR_NOT_UNIQUE
                }
                if (error_code == -0x7ff8daac) {
LAB_14000bab1:
                  return "DNS_ERROR_NON_RFC_NAME";  // DNS_ERROR_NON_RFC_NAME
                }
                if (error_code == -0x7ff8daab) {
LAB_14000baa9:
                  return "DNS_STATUS_FQDN";  // DNS_STATUS_FQDN
                }
                if (error_code == -0x7ff8daaa) {
LAB_14000baa1:
                  return "DNS_STATUS_DOTTED_NAME";  // DNS_STATUS_DOTTED_NAME
                }
                if (error_code == -0x7ff8daa9) {
LAB_14000ba99:
                  return "DNS_STATUS_SINGLE_PART_NAME";  // DNS_STATUS_SINGLE_PART_NAME
                }
                if (error_code == -0x7ff8da80) goto LAB_14000bac9;
                if (error_code == -0x7ff8da7f) goto LAB_14000bb32;
                if (error_code == -0x7ff8da7e) goto LAB_140003ff1;
              }
            }
            else {
              switch(error_code) {
              case -0x7ff8da7c:
switchD_14000401c_caseD_80072584:
                return "DNS_ERROR_ZONE_CONFIGURATION_ERROR";  // DNS_ERROR_ZONE_CONFIGURATION_ERROR
              case -0x7ff8da7b:
switchD_14000401c_caseD_80072585:
                return "DNS_ERROR_ZONE_HAS_NO_SOA_RECORD";  // DNS_ERROR_ZONE_HAS_NO_SOA_RECORD
              case -0x7ff8da7a:
switchD_14000401c_caseD_80072586:
                return "DNS_ERROR_ZONE_HAS_NO_NS_RECORDS";  // DNS_ERROR_ZONE_HAS_NO_NS_RECORDS
              case -0x7ff8da79:
switchD_14000401c_caseD_80072587:
                return "DNS_ERROR_ZONE_LOCKED";  // DNS_ERROR_ZONE_LOCKED
              case -0x7ff8da78:
switchD_14000401c_caseD_80072588:
                return "DNS_ERROR_ZONE_CREATION_FAILED";  // DNS_ERROR_ZONE_CREATION_FAILED
              case -0x7ff8da77:
switchD_14000401c_caseD_80072589:
                return "DNS_ERROR_ZONE_ALREADY_EXISTS";  // DNS_ERROR_ZONE_ALREADY_EXISTS
              case -0x7ff8da76:
switchD_14000401c_caseD_8007258a:
                return "DNS_ERROR_AUTOZONE_ALREADY_EXISTS";  // DNS_ERROR_AUTOZONE_ALREADY_EXISTS
              case -0x7ff8da75:
switchD_14000401c_caseD_8007258b:
                return "DNS_ERROR_INVALID_ZONE_TYPE";  // DNS_ERROR_INVALID_ZONE_TYPE
              case -0x7ff8da74:
switchD_14000401c_caseD_8007258c:
                return "DNS_ERROR_SECONDARY_REQUIRES_MASTER_IP";  // DNS_ERROR_SECONDARY_REQUIRES_MASTER_IP
              case -0x7ff8da73:
switchD_14000401c_caseD_8007258d:
                return "DNS_ERROR_ZONE_NOT_SECONDARY";  // DNS_ERROR_ZONE_NOT_SECONDARY
              case -0x7ff8da72:
switchD_14000401c_caseD_8007258e:
                return "DNS_ERROR_NEED_SECONDARY_ADDRESSES";  // DNS_ERROR_NEED_SECONDARY_ADDRESSES
              case -0x7ff8da71:
                goto switchD_14000401c_caseD_8007258f;
              case -0x7ff8da70:
switchD_14000401c_caseD_80072590:
                return "DNS_ERROR_NEED_WINS_SERVERS";  // DNS_ERROR_NEED_WINS_SERVERS
              case -0x7ff8da6f:
switchD_14000401c_caseD_80072591:
                return "DNS_ERROR_NBSTAT_INIT_FAILED";  // DNS_ERROR_NBSTAT_INIT_FAILED
              case -0x7ff8da6e:
switchD_14000401c_caseD_80072592:
                return "DNS_ERROR_SOA_DELETE_INVALID";  // DNS_ERROR_SOA_DELETE_INVALID
              case -0x7ff8da6d:
switchD_14000401c_caseD_80072593:
                return "DNS_ERROR_FORWARDER_ALREADY_EXISTS";  // DNS_ERROR_FORWARDER_ALREADY_EXISTS
              case -0x7ff8da6c:
switchD_14000401c_caseD_80072594:
                return "DNS_ERROR_ZONE_REQUIRES_MASTER_IP";  // DNS_ERROR_ZONE_REQUIRES_MASTER_IP
              }
            }
          }
          else if (error_code < -0x7ff8da10) {
            if (error_code == -0x7ff8da11) {
LAB_14000bd42:
              return "DNS_ERROR_RECORD_ALREADY_EXISTS";  // DNS_ERROR_RECORD_ALREADY_EXISTS
            }
            if (error_code < -0x7ff8da19) {
              if (error_code == -0x7ff8da1a) goto LAB_14000bc7c;
              if (error_code == -0x7ff8da4e) {
LAB_14000bbe7:
                return "DNS_ERROR_DATAFILE_BASE";  // DNS_ERROR_DATAFILE_BASE
              }
              if (error_code == -0x7ff8da4d) goto LAB_14000bc1f;
              if (error_code == -0x7ff8da4c) goto LAB_14000bc74;
              if (error_code == -0x7ff8da4b) goto LAB_14000bc6c;
              if (error_code == -0x7ff8da4a) goto LAB_14000bc64;
              if (error_code == -0x7ff8da49) goto LAB_14000bc5c;
              if (error_code == -0x7ff8da1c) goto LAB_14000bc54;
              if (error_code == -0x7ff8da1b) goto LAB_14000bc4c;
            }
            else {
              if (error_code == -0x7ff8da19) {
LAB_14000bced:
                return "DNS_ERROR_NODE_CREATION_FAILED";  // DNS_ERROR_NODE_CREATION_FAILED
              }
              if (error_code == -0x7ff8da18) {
LAB_14000bce5:
                return "DNS_ERROR_UNKNOWN_RECORD_TYPE";  // DNS_ERROR_UNKNOWN_RECORD_TYPE
              }
              if (error_code == -0x7ff8da17) {
LAB_14000bcdd:
                return "DNS_ERROR_RECORD_TIMED_OUT";  // DNS_ERROR_RECORD_TIMED_OUT
              }
              if (error_code == -0x7ff8da16) {
LAB_14000bcd5:
                return "DNS_ERROR_NAME_NOT_IN_ZONE";  // DNS_ERROR_NAME_NOT_IN_ZONE
              }
              if (error_code == -0x7ff8da15) {
LAB_14000bccd:
                return "DNS_ERROR_CNAME_LOOP";  // DNS_ERROR_CNAME_LOOP
              }
              if (error_code == -0x7ff8da14) {
LAB_14000bcc5:
                return "DNS_ERROR_NODE_IS_CNAME";  // DNS_ERROR_NODE_IS_CNAME
              }
              if (error_code == -0x7ff8da13) {
LAB_14000bcbd:
                return "DNS_ERROR_CNAME_COLLISION";  // DNS_ERROR_CNAME_COLLISION
              }
              if (error_code == -0x7ff8da12) goto LAB_140004105;
            }
          }
          else if (error_code < -0x7ff8d9e9) {
            if (error_code == -0x7ff8d9ea) {
LAB_14000bdd1:
              return "DNS_ERROR_OPERATION_BASE";  // DNS_ERROR_OPERATION_BASE
            }
            if (error_code == -0x7ff8da10) {
LAB_14000bd3a:
              return "DNS_ERROR_SECONDARY_DATA";  // DNS_ERROR_SECONDARY_DATA
            }
            if (error_code == -0x7ff8da0f) {
LAB_14000bd32:
              return "DNS_ERROR_NO_CREATE_CACHE_DATA";  // DNS_ERROR_NO_CREATE_CACHE_DATA
            }
            if (error_code == -0x7ff8da0e) {
LAB_14000bd2a:
              return "DNS_ERROR_NAME_DOES_NOT_EXIST";  // DNS_ERROR_NAME_DOES_NOT_EXIST
            }
            if (error_code == -0x7ff8da0d) {
LAB_14000bd22:
              return "DNS_WARNING_PTR_CREATE_FAILED";  // DNS_WARNING_PTR_CREATE_FAILED
            }
            if (error_code == -0x7ff8da0c) {
LAB_14000bd1a:
              return "DNS_WARNING_DOMAIN_UNDELETED";  // DNS_WARNING_DOMAIN_UNDELETED
            }
            if (error_code == -0x7ff8da0b) goto LAB_14000bd4a;
            if (error_code == -0x7ff8da0a) goto LAB_14000bdd9;
            if (error_code == -0x7ff8da09) goto LAB_14000417c;
          }
          else {
            if (error_code == -0x7ff8d9e9) {
LAB_14000bdc9:
              return "DNS_INFO_AXFR_COMPLETE";  // DNS_INFO_AXFR_COMPLETE
            }
            if (error_code == -0x7ff8d9e8) {
LAB_14000bdc1:
              return "DNS_ERROR_AXFR";  // DNS_ERROR_AXFR
            }
            if (error_code == -0x7ff8d9e7) {
LAB_14000bdb9:
              return "DNS_INFO_ADDED_LOCAL_WINS";  // DNS_INFO_ADDED_LOCAL_WINS
            }
            if (error_code == -0x7ff8d9b8) {
LAB_14000bdb1:
              return "DNS_ERROR_SECURE_BASE";  // DNS_ERROR_SECURE_BASE
            }
            if (error_code == -0x7ff8d9b7) goto LAB_14000bde1;
            if (error_code == -0x7ff8d986) goto LAB_14000be3f;
            if (error_code == -0x7ff8d985) goto LAB_14000be37;
            if (error_code == -0x7ff8d984) goto LAB_1400041e4;
          }
        }
        else if (error_code < -0x7ff8d8b3) {
          if (error_code == -0x7ff8d8b4) {
switchD_14000bf40_caseD_274c:
            return "WSAETIMEDOUT";  // WSAETIMEDOUT
          }
          if (error_code < -0x7ff8d8c5) {
            if (error_code == -0x7ff8d8c6) goto LAB_14000bf15;
            if (error_code < -0x7ff8d8d9) {
              if (error_code == -0x7ff8d8da) {
LAB_14000be90:
                return "WSAEINVAL";  // WSAEINVAL
              }
              if (error_code == -0x7ff8d953) {
LAB_14000be27:
                return "DNS_ERROR_DP_DOES_NOT_EXIST";  // DNS_ERROR_DP_DOES_NOT_EXIST
              }
              if (error_code == -0x7ff8d952) {
LAB_14000be1f:
                return "DNS_ERROR_DP_ALREADY_EXISTS";  // DNS_ERROR_DP_ALREADY_EXISTS
              }
              if (error_code == -0x7ff8d951) {
LAB_14000be17:
                return "DNS_ERROR_DP_NOT_ENLISTED";  // DNS_ERROR_DP_NOT_ENLISTED
              }
              if (error_code == -0x7ff8d950) goto LAB_14000be47;
              if (error_code == -0x7ff8d8f0) goto LAB_14000beb0;
              if (error_code == -0x7ff8d8ec) goto LAB_14000bea8;
              if (error_code == -0x7ff8d8e7) goto LAB_14000bea0;
              if (error_code == -0x7ff8d8e3) goto LAB_14000be98;
              if (error_code == -0x7ff8d8e2) goto LAB_14000428d;
            }
            else {
              if (error_code == -0x7ff8d8d8) {
LAB_14000be88:
                return "WSAEMFILE";  // WSAEMFILE
              }
              if (error_code == -0x7ff8d8cd) goto LAB_14000beb8;
              if (error_code == -0x7ff8d8cc) goto LAB_14000bf0d;
              if (error_code == -0x7ff8d8cb) goto LAB_14000bf05;
              if (error_code == -0x7ff8d8ca) goto LAB_14000befd;
              if (error_code == -0x7ff8d8c9) goto LAB_14000bef5;
              if (error_code == -0x7ff8d8c8) goto LAB_14000beed;
              if (error_code == -0x7ff8d8c7) goto LAB_14000bee5;
            }
          }
          else {
            switch(error_code) {
            case -0x7ff8d8c5:
              goto switchD_14000431d_caseD_8007273b;
            case -0x7ff8d8c4:
              goto switchD_14000431d_caseD_8007273c;
            case -0x7ff8d8c3:
              goto switchD_14000431d_caseD_8007273d;
            case -0x7ff8d8c2:
              goto switchD_14000431d_caseD_8007273e;
            case -0x7ff8d8c1:
              goto switchD_14000431d_caseD_8007273f;
            case -0x7ff8d8c0:
              goto switchD_14000431d_caseD_80072740;
            case -0x7ff8d8bf:
              goto switchD_14000431d_caseD_80072741;
            case -0x7ff8d8be:
              goto switchD_14000431d_caseD_80072742;
            case -0x7ff8d8bd:
              goto switchD_14000431d_caseD_80072743;
            case -0x7ff8d8bc:
              goto switchD_14000431d_caseD_80072744;
            case -0x7ff8d8bb:
              goto switchD_14000431d_caseD_80072745;
            case -0x7ff8d8ba:
              goto switchD_14000431d_caseD_80072746;
            case -0x7ff8d8b9:
              goto switchD_14000431d_caseD_80072747;
            case -0x7ff8d8b8:
              goto switchD_14000431d_caseD_80072748;
            case -0x7ff8d8b7:
              goto switchD_14000431d_caseD_80072749;
            case -0x7ff8d8b6:
              goto switchD_14000431d_caseD_8007274a;
            case -0x7ff8d8b5:
              goto switchD_14000431d_caseD_8007274b;
            }
          }
        }
        else if (error_code < -0x7ff8d506) {
          if (error_code == -0x7ff8d507) {
LAB_14000c10d:
            return "WSAHOST_NOT_FOUND";  // WSAHOST_NOT_FOUND
          }
          switch(error_code) {
          case -0x7ff8d8b3:
            goto switchD_140004359_caseD_8007274d;
          case -0x7ff8d8b2:
            goto switchD_140004359_caseD_8007274e;
          case -0x7ff8d8b1:
            goto switchD_140004359_caseD_8007274f;
          case -0x7ff8d8b0:
            goto switchD_140004359_caseD_80072750;
          case -0x7ff8d8af:
            goto switchD_140004359_caseD_80072751;
          case -0x7ff8d8ae:
            goto switchD_140004359_caseD_80072752;
          case -0x7ff8d8ad:
            goto switchD_140004359_caseD_80072753;
          case -0x7ff8d8ac:
            goto switchD_140004359_caseD_80072754;
          case -0x7ff8d8ab:
            goto switchD_140004359_caseD_80072755;
          case -0x7ff8d8aa:
            goto switchD_140004359_caseD_80072756;
          case -0x7ff8d8a9:
            goto switchD_140004359_caseD_80072757;
          case -0x7ff8d895:
            goto switchD_140004359_caseD_8007276b;
          case -0x7ff8d894:
switchD_140004359_caseD_8007276c:
            return "WSAVERNOTSUPPORTED";  // WSAVERNOTSUPPORTED
          case -0x7ff8d893:
switchD_140004359_caseD_8007276d:
            return "WSANOTINITIALISED";  // WSANOTINITIALISED
          case -0x7ff8d88b:
switchD_140004359_caseD_80072775:
            return "WSAEDISCON";  // WSAEDISCON
          case -0x7ff8d88a:
switchD_140004359_caseD_80072776:
            return "WSAENOMORE";  // WSAENOMORE
          case -0x7ff8d889:
switchD_140004359_caseD_80072777:
            return "WSAECANCELLED";  // WSAECANCELLED
          case -0x7ff8d888:
switchD_140004359_caseD_80072778:
            return "WSAEINVALIDPROCTABLE";  // WSAEINVALIDPROCTABLE
          case -0x7ff8d887:
switchD_140004359_caseD_80072779:
            return "WSAEINVALIDPROVIDER";  // WSAEINVALIDPROVIDER
          case -0x7ff8d886:
switchD_140004359_caseD_8007277a:
            return "WSAEPROVIDERFAILEDINIT";  // WSAEPROVIDERFAILEDINIT
          case -0x7ff8d885:
switchD_140004359_caseD_8007277b:
            return "WSASYSCALLFAILURE";  // WSASYSCALLFAILURE
          case -0x7ff8d884:
switchD_140004359_caseD_8007277c:
            return "WSASERVICE_NOT_FOUND";  // WSASERVICE_NOT_FOUND
          case -0x7ff8d883:
switchD_140004359_caseD_8007277d:
            return "WSATYPE_NOT_FOUND";  // WSATYPE_NOT_FOUND
          case -0x7ff8d882:
switchD_140004359_caseD_8007277e:
            return "WSA_E_NO_MORE";  // WSA_E_NO_MORE
          case -0x7ff8d881:
switchD_140004359_caseD_8007277f:
            return "WSA_E_CANCELLED";  // WSA_E_CANCELLED
          case -0x7ff8d880:
switchD_140004359_caseD_80072780:
            return "WSAEREFUSED";  // WSAEREFUSED
          }
        }
        else {
          if (error_code == -0x7ff8d506) {
LAB_14000c145:
            return "WSATRY_AGAIN";  // WSATRY_AGAIN
          }
          if (error_code == -0x7ff8d505) {
LAB_14000c1b2:
            return "WSANO_RECOVERY";  // WSANO_RECOVERY
          }
          if (error_code == -0x7ff8d504) {
LAB_14000c1aa:
            return "WSANO_DATA";  // WSANO_DATA
          }
          if (error_code == -0x7ff8d503) {
LAB_14000c1a2:
            return "WSA_QOS_RECEIVERS";  // WSA_QOS_RECEIVERS
          }
          if (error_code == -0x7ff8d502) {
LAB_14000c19a:
            return "WSA_QOS_SENDERS";  // WSA_QOS_SENDERS
          }
          if (error_code == -0x7ff8d501) {
LAB_14000c192:
            return "WSA_QOS_NO_SENDERS";  // WSA_QOS_NO_SENDERS
          }
          if (error_code == -0x7ff8d500) {
LAB_14000c18a:
            return "WSA_QOS_NO_RECEIVERS";  // WSA_QOS_NO_RECEIVERS
          }
          if (error_code == -0x7ff8d4ff) {
LAB_14000c182:
            return "WSA_QOS_REQUEST_CONFIRMED";  // WSA_QOS_REQUEST_CONFIRMED
          }
        }
      }
      else if (error_code < -0x7ff8cd37) {
        if (error_code == -0x7ff8cd38) {
LAB_14000c2fc:
          return "ERROR_IPSEC_QM_POLICY_EXISTS";  // ERROR_IPSEC_QM_POLICY_EXISTS
        }
        switch(error_code) {
        case -0x7ff8d4fd:
switchD_1400043f2_caseD_80072b03:
          return "WSA_QOS_POLICY_FAILURE";  // WSA_QOS_POLICY_FAILURE
        case -0x7ff8d4fc:
switchD_1400043f2_caseD_80072b04:
          return "WSA_QOS_BAD_STYLE";  // WSA_QOS_BAD_STYLE
        case -0x7ff8d4fb:
switchD_1400043f2_caseD_80072b05:
          return "WSA_QOS_BAD_OBJECT";  // WSA_QOS_BAD_OBJECT
        case -0x7ff8d4fa:
switchD_1400043f2_caseD_80072b06:
          return "WSA_QOS_TRAFFIC_CTRL_ERROR";  // WSA_QOS_TRAFFIC_CTRL_ERROR
        case -0x7ff8d4f9:
switchD_1400043f2_caseD_80072b07:
          return "WSA_QOS_GENERIC_ERROR";  // WSA_QOS_GENERIC_ERROR
        case -0x7ff8d4f8:
switchD_1400043f2_caseD_80072b08:
          return "WSA_QOS_ESERVICETYPE";  // WSA_QOS_ESERVICETYPE
        case -0x7ff8d4f7:
switchD_1400043f2_caseD_80072b09:
          return "WSA_QOS_EFLOWSPEC";  // WSA_QOS_EFLOWSPEC
        case -0x7ff8d4f6:
switchD_1400043f2_caseD_80072b0a:
          return "WSA_QOS_EPROVSPECBUF";  // WSA_QOS_EPROVSPECBUF
        case -0x7ff8d4f5:
switchD_1400043f2_caseD_80072b0b:
          return "WSA_QOS_EFILTERSTYLE";  // WSA_QOS_EFILTERSTYLE
        case -0x7ff8d4f4:
switchD_1400043f2_caseD_80072b0c:
          return "WSA_QOS_EFILTERTYPE";  // WSA_QOS_EFILTERTYPE
        case -0x7ff8d4f3:
switchD_1400043f2_caseD_80072b0d:
          return "WSA_QOS_EFILTERCOUNT";  // WSA_QOS_EFILTERCOUNT
        case -0x7ff8d4f2:
switchD_1400043f2_caseD_80072b0e:
          return "WSA_QOS_EOBJLENGTH";  // WSA_QOS_EOBJLENGTH
        case -0x7ff8d4f1:
switchD_1400043f2_caseD_80072b0f:
          return "WSA_QOS_EFLOWCOUNT";  // WSA_QOS_EFLOWCOUNT
        case -0x7ff8d4f0:
switchD_1400043f2_caseD_80072b10:
          return "WSA_QOS_EUNKOWNPSOBJ";  // WSA_QOS_EUNKOWNPSOBJ
        case -0x7ff8d4ef:
switchD_1400043f2_caseD_80072b11:
          return "WSA_QOS_EPOLICYOBJ";  // WSA_QOS_EPOLICYOBJ
        case -0x7ff8d4ee:
switchD_1400043f2_caseD_80072b12:
          return "WSA_QOS_EFLOWDESC";  // WSA_QOS_EFLOWDESC
        case -0x7ff8d4ed:
switchD_1400043f2_caseD_80072b13:
          return "WSA_QOS_EPSFLOWSPEC";  // WSA_QOS_EPSFLOWSPEC
        case -0x7ff8d4ec:
switchD_1400043f2_caseD_80072b14:
          return "WSA_QOS_EPSFILTERSPEC";  // WSA_QOS_EPSFILTERSPEC
        case -0x7ff8d4eb:
switchD_1400043f2_caseD_80072b15:
          return "WSA_QOS_ESDMODEOBJ";  // WSA_QOS_ESDMODEOBJ
        case -0x7ff8d4ea:
switchD_1400043f2_caseD_80072b16:
          return "WSA_QOS_ESHAPERATEOBJ";  // WSA_QOS_ESHAPERATEOBJ
        case -0x7ff8d4e9:
switchD_1400043f2_caseD_80072b17:
          return "WSA_QOS_RESERVED_PETYPE";  // WSA_QOS_RESERVED_PETYPE
        }
      }
      else if (error_code < -0x7ff8ca17) {
        if (error_code == -0x7ff8ca18) {
LAB_14000c4be:
          return "ERROR_IPSEC_IKE_NEG_STATUS_BEGIN";  // ERROR_IPSEC_IKE_NEG_STATUS_BEGIN
        }
        switch(error_code) {
        case -0x7ff8cd37:
switchD_140004426_caseD_800732c9:
          return "ERROR_IPSEC_QM_POLICY_NOT_FOUND";  // ERROR_IPSEC_QM_POLICY_NOT_FOUND
        case -0x7ff8cd36:
switchD_140004426_caseD_800732ca:
          return "ERROR_IPSEC_QM_POLICY_IN_USE";  // ERROR_IPSEC_QM_POLICY_IN_USE
        case -0x7ff8cd35:
switchD_140004426_caseD_800732cb:
          return "ERROR_IPSEC_MM_POLICY_EXISTS";  // ERROR_IPSEC_MM_POLICY_EXISTS
        case -0x7ff8cd34:
switchD_140004426_caseD_800732cc:
          return "ERROR_IPSEC_MM_POLICY_NOT_FOUND";  // ERROR_IPSEC_MM_POLICY_NOT_FOUND
        case -0x7ff8cd33:
switchD_140004426_caseD_800732cd:
          return "ERROR_IPSEC_MM_POLICY_IN_USE";  // ERROR_IPSEC_MM_POLICY_IN_USE
        case -0x7ff8cd32:
switchD_140004426_caseD_800732ce:
          return "ERROR_IPSEC_MM_FILTER_EXISTS";  // ERROR_IPSEC_MM_FILTER_EXISTS
        case -0x7ff8cd31:
switchD_140004426_caseD_800732cf:
          return "ERROR_IPSEC_MM_FILTER_NOT_FOUND";  // ERROR_IPSEC_MM_FILTER_NOT_FOUND
        case -0x7ff8cd30:
switchD_140004426_caseD_800732d0:
          return "ERROR_IPSEC_TRANSPORT_FILTER_EXISTS";  // ERROR_IPSEC_TRANSPORT_FILTER_EXISTS
        case -0x7ff8cd2f:
switchD_140004426_caseD_800732d1:
          return "ERROR_IPSEC_TRANSPORT_FILTER_NOT_FOUND";  // ERROR_IPSEC_TRANSPORT_FILTER_NOT_FOUND
        case -0x7ff8cd2e:
switchD_140004426_caseD_800732d2:
          return "ERROR_IPSEC_MM_AUTH_EXISTS";  // ERROR_IPSEC_MM_AUTH_EXISTS
        case -0x7ff8cd2d:
switchD_140004426_caseD_800732d3:
          return "ERROR_IPSEC_MM_AUTH_NOT_FOUND";  // ERROR_IPSEC_MM_AUTH_NOT_FOUND
        case -0x7ff8cd2c:
switchD_140004426_caseD_800732d4:
          return "ERROR_IPSEC_MM_AUTH_IN_USE";  // ERROR_IPSEC_MM_AUTH_IN_USE
        case -0x7ff8cd2b:
switchD_140004426_caseD_800732d5:
          return "ERROR_IPSEC_DEFAULT_MM_POLICY_NOT_FOUND";  // ERROR_IPSEC_DEFAULT_MM_POLICY_NOT_FOUND
        case -0x7ff8cd2a:
switchD_140004426_caseD_800732d6:
          return "ERROR_IPSEC_DEFAULT_MM_AUTH_NOT_FOUND";  // ERROR_IPSEC_DEFAULT_MM_AUTH_NOT_FOUND
        case -0x7ff8cd29:
          goto switchD_140004426_caseD_800732d7;
        case -0x7ff8cd28:
switchD_140004426_caseD_800732d8:
          return "ERROR_IPSEC_TUNNEL_FILTER_EXISTS";  // ERROR_IPSEC_TUNNEL_FILTER_EXISTS
        case -0x7ff8cd27:
switchD_140004426_caseD_800732d9:
          return "ERROR_IPSEC_TUNNEL_FILTER_NOT_FOUND";  // ERROR_IPSEC_TUNNEL_FILTER_NOT_FOUND
        case -0x7ff8cd26:
switchD_140004426_caseD_800732da:
          return "ERROR_IPSEC_MM_FILTER_PENDING_DELETION";  // ERROR_IPSEC_MM_FILTER_PENDING_DELETION
        case -0x7ff8cd25:
switchD_140004426_caseD_800732db:
          return "ERROR_IPSEC_TRANSPORT_FILTER_PENDING_DELETION";  // ERROR_IPSEC_TRANSPORT_FILTER_PENDING_DELETION
        case -0x7ff8cd24:
switchD_140004426_caseD_800732dc:
          return "ERROR_IPSEC_TUNNEL_FILTER_PENDING_DELETION";  // ERROR_IPSEC_TUNNEL_FILTER_PENDING_DELETION
        case -0x7ff8cd23:
switchD_140004426_caseD_800732dd:
          return "ERROR_IPSEC_MM_POLICY_PENDING_DELETION";  // ERROR_IPSEC_MM_POLICY_PENDING_DELETION
        case -0x7ff8cd22:
switchD_140004426_caseD_800732de:
          return "ERROR_IPSEC_MM_AUTH_PENDING_DELETION";  // ERROR_IPSEC_MM_AUTH_PENDING_DELETION
        case -0x7ff8cd21:
switchD_140004426_caseD_800732df:
          return "ERROR_IPSEC_QM_POLICY_PENDING_DELETION";  // ERROR_IPSEC_QM_POLICY_PENDING_DELETION
        }
      }
      else {
        switch(error_code) {
        case -0x7ff8ca17:
switchD_140004457_caseD_800735e9:
          return "ERROR_IPSEC_IKE_AUTH_FAIL";  // ERROR_IPSEC_IKE_AUTH_FAIL
        case -0x7ff8ca16:
switchD_140004457_caseD_800735ea:
          return "ERROR_IPSEC_IKE_ATTRIB_FAIL";  // ERROR_IPSEC_IKE_ATTRIB_FAIL
        case -0x7ff8ca15:
switchD_140004457_caseD_800735eb:
          return "ERROR_IPSEC_IKE_NEGOTIATION_PENDING";  // ERROR_IPSEC_IKE_NEGOTIATION_PENDING
        case -0x7ff8ca14:
switchD_140004457_caseD_800735ec:
          return "ERROR_IPSEC_IKE_GENERAL_PROCESSING_ERROR";  // ERROR_IPSEC_IKE_GENERAL_PROCESSING_ERROR
        case -0x7ff8ca13:
switchD_140004457_caseD_800735ed:
          return "ERROR_IPSEC_IKE_TIMED_OUT";  // ERROR_IPSEC_IKE_TIMED_OUT
        case -0x7ff8ca12:
switchD_140004457_caseD_800735ee:
          return "ERROR_IPSEC_IKE_NO_CERT";  // ERROR_IPSEC_IKE_NO_CERT
        case -0x7ff8ca11:
switchD_140004457_caseD_800735ef:
          return "ERROR_IPSEC_IKE_SA_DELETED";  // ERROR_IPSEC_IKE_SA_DELETED
        case -0x7ff8ca10:
switchD_140004457_caseD_800735f0:
          return "ERROR_IPSEC_IKE_SA_REAPED";  // ERROR_IPSEC_IKE_SA_REAPED
        case -0x7ff8ca0f:
switchD_140004457_caseD_800735f1:
          return "ERROR_IPSEC_IKE_MM_ACQUIRE_DROP";  // ERROR_IPSEC_IKE_MM_ACQUIRE_DROP
        case -0x7ff8ca0e:
switchD_140004457_caseD_800735f2:
          return "ERROR_IPSEC_IKE_QM_ACQUIRE_DROP";  // ERROR_IPSEC_IKE_QM_ACQUIRE_DROP
        case -0x7ff8ca0d:
switchD_140004457_caseD_800735f3:
          return "ERROR_IPSEC_IKE_QUEUE_DROP_MM";  // ERROR_IPSEC_IKE_QUEUE_DROP_MM
        case -0x7ff8ca0c:
switchD_140004457_caseD_800735f4:
          return "ERROR_IPSEC_IKE_QUEUE_DROP_NO_MM";  // ERROR_IPSEC_IKE_QUEUE_DROP_NO_MM
        case -0x7ff8ca0b:
switchD_140004457_caseD_800735f5:
          return "ERROR_IPSEC_IKE_DROP_NO_RESPONSE";  // ERROR_IPSEC_IKE_DROP_NO_RESPONSE
        case -0x7ff8ca0a:
switchD_140004457_caseD_800735f6:
          return "ERROR_IPSEC_IKE_MM_DELAY_DROP";  // ERROR_IPSEC_IKE_MM_DELAY_DROP
        case -0x7ff8ca09:
switchD_140004457_caseD_800735f7:
          return "ERROR_IPSEC_IKE_QM_DELAY_DROP";  // ERROR_IPSEC_IKE_QM_DELAY_DROP
        case -0x7ff8ca08:
switchD_140004457_caseD_800735f8:
          return "ERROR_IPSEC_IKE_ERROR";  // ERROR_IPSEC_IKE_ERROR
        case -0x7ff8ca07:
switchD_140004457_caseD_800735f9:
          return "ERROR_IPSEC_IKE_CRL_FAILED";  // ERROR_IPSEC_IKE_CRL_FAILED
        case -0x7ff8ca06:
switchD_140004457_caseD_800735fa:
          return "ERROR_IPSEC_IKE_INVALID_KEY_USAGE";  // ERROR_IPSEC_IKE_INVALID_KEY_USAGE
        case -0x7ff8ca05:
switchD_140004457_caseD_800735fb:
          return "ERROR_IPSEC_IKE_INVALID_CERT_TYPE";  // ERROR_IPSEC_IKE_INVALID_CERT_TYPE
        case -0x7ff8ca04:
switchD_140004457_caseD_800735fc:
          return "ERROR_IPSEC_IKE_NO_PRIVATE_KEY";  // ERROR_IPSEC_IKE_NO_PRIVATE_KEY
        case -0x7ff8ca02:
switchD_140004457_caseD_800735fe:
          return "ERROR_IPSEC_IKE_DH_FAIL";  // ERROR_IPSEC_IKE_DH_FAIL
        case -0x7ff8ca00:
switchD_140004457_caseD_80073600:
          return "ERROR_IPSEC_IKE_INVALID_HEADER";  // ERROR_IPSEC_IKE_INVALID_HEADER
        case -0x7ff8c9ff:
switchD_140004457_caseD_80073601:
          return "ERROR_IPSEC_IKE_NO_POLICY";  // ERROR_IPSEC_IKE_NO_POLICY
        case -0x7ff8c9fe:
switchD_140004457_caseD_80073602:
          return "ERROR_IPSEC_IKE_INVALID_SIGNATURE";  // ERROR_IPSEC_IKE_INVALID_SIGNATURE
        case -0x7ff8c9fd:
switchD_140004457_caseD_80073603:
          return "ERROR_IPSEC_IKE_KERBEROS_ERROR";  // ERROR_IPSEC_IKE_KERBEROS_ERROR
        case -0x7ff8c9fc:
switchD_140004457_caseD_80073604:
          return "ERROR_IPSEC_IKE_NO_PUBLIC_KEY";  // ERROR_IPSEC_IKE_NO_PUBLIC_KEY
        case -0x7ff8c9fb:
switchD_140004457_caseD_80073605:
          return "ERROR_IPSEC_IKE_PROCESS_ERR";  // ERROR_IPSEC_IKE_PROCESS_ERR
        case -0x7ff8c9fa:
switchD_140004457_caseD_80073606:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_SA";  // ERROR_IPSEC_IKE_PROCESS_ERR_SA
        case -0x7ff8c9f9:
switchD_140004457_caseD_80073607:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_PROP";  // ERROR_IPSEC_IKE_PROCESS_ERR_PROP
        case -0x7ff8c9f8:
switchD_140004457_caseD_80073608:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_TRANS";  // ERROR_IPSEC_IKE_PROCESS_ERR_TRANS
        case -0x7ff8c9f7:
switchD_140004457_caseD_80073609:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_KE";  // ERROR_IPSEC_IKE_PROCESS_ERR_KE
        case -0x7ff8c9f6:
switchD_140004457_caseD_8007360a:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_ID";  // ERROR_IPSEC_IKE_PROCESS_ERR_ID
        case -0x7ff8c9f5:
switchD_140004457_caseD_8007360b:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_CERT";  // ERROR_IPSEC_IKE_PROCESS_ERR_CERT
        case -0x7ff8c9f4:
switchD_140004457_caseD_8007360c:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_CERT_REQ";  // ERROR_IPSEC_IKE_PROCESS_ERR_CERT_REQ
        case -0x7ff8c9f3:
switchD_140004457_caseD_8007360d:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_HASH";  // ERROR_IPSEC_IKE_PROCESS_ERR_HASH
        case -0x7ff8c9f2:
switchD_140004457_caseD_8007360e:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_SIG";  // ERROR_IPSEC_IKE_PROCESS_ERR_SIG
        case -0x7ff8c9f1:
switchD_140004457_caseD_8007360f:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_NONCE";  // ERROR_IPSEC_IKE_PROCESS_ERR_NONCE
        case -0x7ff8c9f0:
switchD_140004457_caseD_80073610:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_NOTIFY";  // ERROR_IPSEC_IKE_PROCESS_ERR_NOTIFY
        case -0x7ff8c9ef:
switchD_140004457_caseD_80073611:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_DELETE";  // ERROR_IPSEC_IKE_PROCESS_ERR_DELETE
        case -0x7ff8c9ee:
switchD_140004457_caseD_80073612:
          return "ERROR_IPSEC_IKE_PROCESS_ERR_VENDOR";  // ERROR_IPSEC_IKE_PROCESS_ERR_VENDOR
        case -0x7ff8c9ed:
switchD_140004457_caseD_80073613:
          return "ERROR_IPSEC_IKE_INVALID_PAYLOAD";  // ERROR_IPSEC_IKE_INVALID_PAYLOAD
        case -0x7ff8c9ec:
switchD_140004457_caseD_80073614:
          return "ERROR_IPSEC_IKE_LOAD_SOFT_SA";  // ERROR_IPSEC_IKE_LOAD_SOFT_SA
        case -0x7ff8c9eb:
switchD_140004457_caseD_80073615:
          return "ERROR_IPSEC_IKE_SOFT_SA_TORN_DOWN";  // ERROR_IPSEC_IKE_SOFT_SA_TORN_DOWN
        case -0x7ff8c9ea:
switchD_140004457_caseD_80073616:
          return "ERROR_IPSEC_IKE_INVALID_COOKIE";  // ERROR_IPSEC_IKE_INVALID_COOKIE
        case -0x7ff8c9e9:
switchD_140004457_caseD_80073617:
          return "ERROR_IPSEC_IKE_NO_PEER_CERT";  // ERROR_IPSEC_IKE_NO_PEER_CERT
        case -0x7ff8c9e8:
switchD_140004457_caseD_80073618:
          return "ERROR_IPSEC_IKE_PEER_CRL_FAILED";  // ERROR_IPSEC_IKE_PEER_CRL_FAILED
        case -0x7ff8c9e7:
switchD_140004457_caseD_80073619:
          return "ERROR_IPSEC_IKE_POLICY_CHANGE";  // ERROR_IPSEC_IKE_POLICY_CHANGE
        case -0x7ff8c9e6:
switchD_140004457_caseD_8007361a:
          return "ERROR_IPSEC_IKE_NO_MM_POLICY";  // ERROR_IPSEC_IKE_NO_MM_POLICY
        case -0x7ff8c9e5:
switchD_140004457_caseD_8007361b:
          return "ERROR_IPSEC_IKE_NOTCBPRIV";  // ERROR_IPSEC_IKE_NOTCBPRIV
        case -0x7ff8c9e4:
switchD_140004457_caseD_8007361c:
          return "ERROR_IPSEC_IKE_SECLOADFAIL";  // ERROR_IPSEC_IKE_SECLOADFAIL
        case -0x7ff8c9e3:
          goto switchD_140004457_caseD_8007361d;
        case -0x7ff8c9e2:
          goto switchD_140004457_caseD_8007361e;
        case -0x7ff8c9e1:
          goto switchD_140004457_caseD_8007361f;
        case -0x7ff8c9e0:
          goto switchD_140004457_caseD_80073620;
        case -0x7ff8c9df:
          goto switchD_140004457_caseD_80073621;
        case -0x7ff8c9de:
          goto switchD_140004457_caseD_80073622;
        case -0x7ff8c9dd:
          goto switchD_140004457_caseD_80073623;
        case -0x7ff8c9dc:
          goto switchD_140004457_caseD_80073624;
        case -0x7ff8c9db:
          goto switchD_140004457_caseD_80073625;
        case -0x7ff8c9da:
          goto switchD_140004457_caseD_80073626;
        case -0x7ff8c9d9:
          goto switchD_140004457_caseD_80073627;
        case -0x7ff8c9d8:
          goto switchD_140004457_caseD_80073628;
        case -0x7ff8c9d7:
          goto switchD_140004457_caseD_80073629;
        case -0x7ff8c9d6:
          goto switchD_140004457_caseD_8007362a;
        case -0x7ff8c9d5:
          goto switchD_140004457_caseD_8007362b;
        case -0x7ff8c9d4:
          goto switchD_140004457_caseD_8007362c;
        case -0x7ff8c9d3:
          goto switchD_140004457_caseD_8007362d;
        case -0x7ff8c9d2:
          goto switchD_140004457_caseD_8007362e;
        case -0x7ff8c9d1:
          goto switchD_140004457_caseD_8007362f;
        case -0x7ff8c9d0:
          goto switchD_140004457_caseD_80073630;
        case -0x7ff8c9cf:
          goto switchD_140004457_caseD_80073631;
        case -0x7ff8c9ce:
          goto switchD_140004457_caseD_80073632;
        case -0x7ff8c9cd:
          goto switchD_140004457_caseD_80073633;
        case -0x7ff8c9cc:
          goto switchD_140004457_caseD_80073634;
        case -0x7ff8c9cb:
          goto switchD_140004457_caseD_80073635;
        case -0x7ff8c9ca:
          goto switchD_140004457_caseD_80073636;
        case -0x7ff8c9c9:
          goto switchD_140004457_caseD_80073637;
        case -0x7ff8c9c7:
          goto switchD_140004457_caseD_80073639;
        case -0x7ff8c9c6:
          goto switchD_140004457_caseD_8007363a;
        case -0x7ff8c9c5:
          goto switchD_140004457_caseD_8007363b;
        case -0x7ff8c9b7:
          goto switchD_140004457_caseD_80073649;
        case -0x7ff8c950:
          goto switchD_140004457_caseD_800736b0;
        case -0x7ff8c94f:
          goto switchD_140004457_caseD_800736b1;
        case -0x7ff8c94e:
          goto switchD_140004457_caseD_800736b2;
        case -0x7ff8c94d:
          goto switchD_140004457_caseD_800736b3;
        case -0x7ff8c94c:
          goto switchD_140004457_caseD_800736b4;
        case -0x7ff8c94b:
          goto switchD_140004457_caseD_800736b5;
        case -0x7ff8c94a:
          goto switchD_140004457_caseD_800736b6;
        case -0x7ff8c949:
          goto switchD_140004457_caseD_800736b7;
        case -0x7ff8c948:
          goto switchD_140004457_caseD_800736b8;
        case -0x7ff8c947:
          goto switchD_140004457_caseD_800736b9;
        case -0x7ff8c946:
          goto switchD_140004457_caseD_800736ba;
        case -0x7ff8c945:
          goto switchD_140004457_caseD_800736bb;
        case -0x7ff8c944:
          goto switchD_140004457_caseD_800736bc;
        case -0x7ff8c943:
          goto switchD_140004457_caseD_800736bd;
        case -0x7ff8c942:
          goto switchD_140004457_caseD_800736be;
        case -0x7ff8c941:
          goto switchD_140004457_caseD_800736bf;
        case -0x7ff8c940:
          goto switchD_140004457_caseD_800736c0;
        }
      }
    }
    else if (error_code < -0x7ff7fffe) {
      if (error_code == -0x7ff7ffff) {
        return "CO_E_CLASS_CREATE_FAILED";  // CO_E_CLASS_CREATE_FAILED
      }
      switch(error_code) {
      case -0x7ff8c93e:
switchD_140004487_caseD_800736c2:
        return "ERROR_SXS_MANIFEST_MISSING_REQUIRED_DEFAULT_NAMESPACE";  // ERROR_SXS_MANIFEST_MISSING_REQUIRED_DEFAULT_NAMESPACE
      case -0x7ff8c93d:
switchD_140004487_caseD_800736c3:
        return "ERROR_SXS_MANIFEST_INVALID_REQUIRED_DEFAULT_NAMESPACE";  // ERROR_SXS_MANIFEST_INVALID_REQUIRED_DEFAULT_NAMESPACE
      case -0x7ff8c93c:
switchD_140004487_caseD_800736c4:
        return "ERROR_SXS_PRIVATE_MANIFEST_CROSS_PATH_WITH_REPARSE_POINT";  // ERROR_SXS_PRIVATE_MANIFEST_CROSS_PATH_WITH_REPARSE_POINT
      case -0x7ff8c93b:
switchD_140004487_caseD_800736c5:
        return "ERROR_SXS_DUPLICATE_DLL_NAME";  // ERROR_SXS_DUPLICATE_DLL_NAME
      case -0x7ff8c93a:
switchD_140004487_caseD_800736c6:
        return "ERROR_SXS_DUPLICATE_WINDOWCLASS_NAME";  // ERROR_SXS_DUPLICATE_WINDOWCLASS_NAME
      case -0x7ff8c939:
switchD_140004487_caseD_800736c7:
        return "ERROR_SXS_DUPLICATE_CLSID";  // ERROR_SXS_DUPLICATE_CLSID
      case -0x7ff8c938:
switchD_140004487_caseD_800736c8:
        return "ERROR_SXS_DUPLICATE_IID";  // ERROR_SXS_DUPLICATE_IID
      case -0x7ff8c937:
switchD_140004487_caseD_800736c9:
        return "ERROR_SXS_DUPLICATE_TLBID";  // ERROR_SXS_DUPLICATE_TLBID
      case -0x7ff8c936:
switchD_140004487_caseD_800736ca:
        return "ERROR_SXS_DUPLICATE_PROGID";  // ERROR_SXS_DUPLICATE_PROGID
      case -0x7ff8c935:
switchD_140004487_caseD_800736cb:
        return "ERROR_SXS_DUPLICATE_ASSEMBLY_NAME";  // ERROR_SXS_DUPLICATE_ASSEMBLY_NAME
      case -0x7ff8c934:
switchD_140004487_caseD_800736cc:
        return "ERROR_SXS_FILE_HASH_MISMATCH";  // ERROR_SXS_FILE_HASH_MISMATCH
      case -0x7ff8c933:
switchD_140004487_caseD_800736cd:
        return "ERROR_SXS_POLICY_PARSE_ERROR";  // ERROR_SXS_POLICY_PARSE_ERROR
      case -0x7ff8c932:
switchD_140004487_caseD_800736ce:
        return "ERROR_SXS_XML_E_MISSINGQUOTE";  // ERROR_SXS_XML_E_MISSINGQUOTE
      case -0x7ff8c931:
switchD_140004487_caseD_800736cf:
        return "ERROR_SXS_XML_E_COMMENTSYNTAX";  // ERROR_SXS_XML_E_COMMENTSYNTAX
      case -0x7ff8c930:
switchD_140004487_caseD_800736d0:
        return "ERROR_SXS_XML_E_BADSTARTNAMECHAR";  // ERROR_SXS_XML_E_BADSTARTNAMECHAR
      case -0x7ff8c92f:
switchD_140004487_caseD_800736d1:
        return "ERROR_SXS_XML_E_BADNAMECHAR";  // ERROR_SXS_XML_E_BADNAMECHAR
      case -0x7ff8c92e:
switchD_140004487_caseD_800736d2:
        return "ERROR_SXS_XML_E_BADCHARINSTRING";  // ERROR_SXS_XML_E_BADCHARINSTRING
      case -0x7ff8c92d:
switchD_140004487_caseD_800736d3:
        return "ERROR_SXS_XML_E_XMLDECLSYNTAX";  // ERROR_SXS_XML_E_XMLDECLSYNTAX
      case -0x7ff8c92c:
switchD_140004487_caseD_800736d4:
        return "ERROR_SXS_XML_E_BADCHARDATA";  // ERROR_SXS_XML_E_BADCHARDATA
      case -0x7ff8c92b:
switchD_140004487_caseD_800736d5:
        return "ERROR_SXS_XML_E_MISSINGWHITESPACE";  // ERROR_SXS_XML_E_MISSINGWHITESPACE
      case -0x7ff8c92a:
switchD_140004487_caseD_800736d6:
        return "ERROR_SXS_XML_E_EXPECTINGTAGEND";  // ERROR_SXS_XML_E_EXPECTINGTAGEND
      case -0x7ff8c929:
switchD_140004487_caseD_800736d7:
        return "ERROR_SXS_XML_E_MISSINGSEMICOLON";  // ERROR_SXS_XML_E_MISSINGSEMICOLON
      case -0x7ff8c928:
switchD_140004487_caseD_800736d8:
        return "ERROR_SXS_XML_E_UNBALANCEDPAREN";  // ERROR_SXS_XML_E_UNBALANCEDPAREN
      case -0x7ff8c927:
switchD_140004487_caseD_800736d9:
        return "ERROR_SXS_XML_E_INTERNALERROR";  // ERROR_SXS_XML_E_INTERNALERROR
      case -0x7ff8c926:
switchD_140004487_caseD_800736da:
        return "ERROR_SXS_XML_E_UNEXPECTED_WHITESPACE";  // ERROR_SXS_XML_E_UNEXPECTED_WHITESPACE
      case -0x7ff8c925:
switchD_140004487_caseD_800736db:
        return "ERROR_SXS_XML_E_INCOMPLETE_ENCODING";  // ERROR_SXS_XML_E_INCOMPLETE_ENCODING
      case -0x7ff8c924:
switchD_140004487_caseD_800736dc:
        return "ERROR_SXS_XML_E_MISSING_PAREN";  // ERROR_SXS_XML_E_MISSING_PAREN
      case -0x7ff8c923:
switchD_140004487_caseD_800736dd:
        return "ERROR_SXS_XML_E_EXPECTINGCLOSEQUOTE";  // ERROR_SXS_XML_E_EXPECTINGCLOSEQUOTE
      case -0x7ff8c922:
switchD_140004487_caseD_800736de:
        return "ERROR_SXS_XML_E_MULTIPLE_COLONS";  // ERROR_SXS_XML_E_MULTIPLE_COLONS
      case -0x7ff8c921:
switchD_140004487_caseD_800736df:
        return "ERROR_SXS_XML_E_INVALID_DECIMAL";  // ERROR_SXS_XML_E_INVALID_DECIMAL
      case -0x7ff8c920:
switchD_140004487_caseD_800736e0:
        return "ERROR_SXS_XML_E_INVALID_HEXIDECIMAL";  // ERROR_SXS_XML_E_INVALID_HEXIDECIMAL
      case -0x7ff8c91f:
switchD_140004487_caseD_800736e1:
        return "ERROR_SXS_XML_E_INVALID_UNICODE";  // ERROR_SXS_XML_E_INVALID_UNICODE
      case -0x7ff8c91e:
switchD_140004487_caseD_800736e2:
        return "ERROR_SXS_XML_E_WHITESPACEORQUESTIONMARK";  // ERROR_SXS_XML_E_WHITESPACEORQUESTIONMARK
      case -0x7ff8c91d:
switchD_140004487_caseD_800736e3:
        return "ERROR_SXS_XML_E_UNEXPECTEDENDTAG";  // ERROR_SXS_XML_E_UNEXPECTEDENDTAG
      case -0x7ff8c91c:
switchD_140004487_caseD_800736e4:
        return "ERROR_SXS_XML_E_UNCLOSEDTAG";  // ERROR_SXS_XML_E_UNCLOSEDTAG
      case -0x7ff8c91b:
switchD_140004487_caseD_800736e5:
        return "ERROR_SXS_XML_E_DUPLICATEATTRIBUTE";  // ERROR_SXS_XML_E_DUPLICATEATTRIBUTE
      case -0x7ff8c91a:
switchD_140004487_caseD_800736e6:
        return "ERROR_SXS_XML_E_MULTIPLEROOTS";  // ERROR_SXS_XML_E_MULTIPLEROOTS
      case -0x7ff8c919:
switchD_140004487_caseD_800736e7:
        return "ERROR_SXS_XML_E_INVALIDATROOTLEVEL";  // ERROR_SXS_XML_E_INVALIDATROOTLEVEL
      case -0x7ff8c918:
switchD_140004487_caseD_800736e8:
        return "ERROR_SXS_XML_E_BADXMLDECL";  // ERROR_SXS_XML_E_BADXMLDECL
      case -0x7ff8c917:
switchD_140004487_caseD_800736e9:
        return "ERROR_SXS_XML_E_MISSINGROOT";  // ERROR_SXS_XML_E_MISSINGROOT
      case -0x7ff8c916:
switchD_140004487_caseD_800736ea:
        return "ERROR_SXS_XML_E_UNEXPECTEDEOF";  // ERROR_SXS_XML_E_UNEXPECTEDEOF
      case -0x7ff8c915:
switchD_140004487_caseD_800736eb:
        return "ERROR_SXS_XML_E_BADPEREFINSUBSET";  // ERROR_SXS_XML_E_BADPEREFINSUBSET
      case -0x7ff8c914:
switchD_140004487_caseD_800736ec:
        return "ERROR_SXS_XML_E_UNCLOSEDSTARTTAG";  // ERROR_SXS_XML_E_UNCLOSEDSTARTTAG
      case -0x7ff8c913:
switchD_140004487_caseD_800736ed:
        return "ERROR_SXS_XML_E_UNCLOSEDENDTAG";  // ERROR_SXS_XML_E_UNCLOSEDENDTAG
      case -0x7ff8c912:
switchD_140004487_caseD_800736ee:
        return "ERROR_SXS_XML_E_UNCLOSEDSTRING";  // ERROR_SXS_XML_E_UNCLOSEDSTRING
      case -0x7ff8c911:
switchD_140004487_caseD_800736ef:
        return "ERROR_SXS_XML_E_UNCLOSEDCOMMENT";  // ERROR_SXS_XML_E_UNCLOSEDCOMMENT
      case -0x7ff8c910:
switchD_140004487_caseD_800736f0:
        return "ERROR_SXS_XML_E_UNCLOSEDDECL";  // ERROR_SXS_XML_E_UNCLOSEDDECL
      case -0x7ff8c90f:
switchD_140004487_caseD_800736f1:
        return "ERROR_SXS_XML_E_UNCLOSEDCDATA";  // ERROR_SXS_XML_E_UNCLOSEDCDATA
      case -0x7ff8c90e:
switchD_140004487_caseD_800736f2:
        return "ERROR_SXS_XML_E_RESERVEDNAMESPACE";  // ERROR_SXS_XML_E_RESERVEDNAMESPACE
      case -0x7ff8c90d:
switchD_140004487_caseD_800736f3:
        return "ERROR_SXS_XML_E_INVALIDENCODING";  // ERROR_SXS_XML_E_INVALIDENCODING
      case -0x7ff8c90c:
switchD_140004487_caseD_800736f4:
        return "ERROR_SXS_XML_E_INVALIDSWITCH";  // ERROR_SXS_XML_E_INVALIDSWITCH
      case -0x7ff8c90b:
switchD_140004487_caseD_800736f5:
        return "ERROR_SXS_XML_E_BADXMLCASE";  // ERROR_SXS_XML_E_BADXMLCASE
      case -0x7ff8c90a:
switchD_140004487_caseD_800736f6:
        return "ERROR_SXS_XML_E_INVALID_STANDALONE";  // ERROR_SXS_XML_E_INVALID_STANDALONE
      case -0x7ff8c909:
switchD_140004487_caseD_800736f7:
        return "ERROR_SXS_XML_E_UNEXPECTED_STANDALONE";  // ERROR_SXS_XML_E_UNEXPECTED_STANDALONE
      case -0x7ff8c908:
switchD_140004487_caseD_800736f8:
        return "ERROR_SXS_XML_E_INVALID_VERSION";  // ERROR_SXS_XML_E_INVALID_VERSION
      case -0x7ff8c907:
switchD_140004487_caseD_800736f9:
        return "ERROR_SXS_XML_E_MISSINGEQUALS";  // ERROR_SXS_XML_E_MISSINGEQUALS
      case -0x7ff8c906:
switchD_140004487_caseD_800736fa:
        return "ERROR_SXS_PROTECTION_RECOVERY_FAILED";  // ERROR_SXS_PROTECTION_RECOVERY_FAILED
      case -0x7ff8c905:
switchD_140004487_caseD_800736fb:
        return "ERROR_SXS_PROTECTION_PUBLIC_KEY_TOO_SHORT";  // ERROR_SXS_PROTECTION_PUBLIC_KEY_TOO_SHORT
      case -0x7ff8c904:
switchD_140004487_caseD_800736fc:
        return "ERROR_SXS_PROTECTION_CATALOG_NOT_VALID";  // ERROR_SXS_PROTECTION_CATALOG_NOT_VALID
      case -0x7ff8c903:
switchD_140004487_caseD_800736fd:
        return "ERROR_SXS_UNTRANSLATABLE_HRESULT";  // ERROR_SXS_UNTRANSLATABLE_HRESULT
      case -0x7ff8c902:
switchD_140004487_caseD_800736fe:
        return "ERROR_SXS_PROTECTION_CATALOG_FILE_MISSING";  // ERROR_SXS_PROTECTION_CATALOG_FILE_MISSING
      case -0x7ff8c901:
switchD_140004487_caseD_800736ff:
        return "ERROR_SXS_MISSING_ASSEMBLY_IDENTITY_ATTRIBUTE";  // ERROR_SXS_MISSING_ASSEMBLY_IDENTITY_ATTRIBUTE
      case -0x7ff8c900:
switchD_140004487_caseD_80073700:
        return "ERROR_SXS_INVALID_ASSEMBLY_IDENTITY_ATTRIBUTE_NAME";  // ERROR_SXS_INVALID_ASSEMBLY_IDENTITY_ATTRIBUTE_NAME
      }
    }
    else if (error_code < -0x7ff6eff7) {
      if (error_code == -0x7ff6eff8) {
        return "CRYPT_E_INVALID_INDEX";  // CRYPT_E_INVALID_INDEX
      }
      if (error_code < -0x7ff6fcf6) {
        if (error_code == -0x7ff6fcf7) {
          return "SEC_E_CANNOT_PACK";  // SEC_E_CANNOT_PACK
        }
        if (error_code < -0x7ff6ffec) {
          if (error_code == -0x7ff6ffed) {
            return "NTE_BAD_PROVIDER";  // NTE_BAD_PROVIDER
          }
          if (error_code < -0x7ff6fffa) {
            if (error_code == -0x7ff6fffb) {
              return "NTE_BAD_DATA";  // NTE_BAD_DATA
            }
            if (error_code < -0x7ff7fff6) {
              if (error_code == -0x7ff7fff7) {
                return "MEM_E_INVALID_ROOT";  // MEM_E_INVALID_ROOT
              }
              if (error_code == -0x7ff7fffe) {
                return "CO_E_SCM_ERROR";  // CO_E_SCM_ERROR
              }
              if (error_code == -0x7ff7fffd) {
                return "CO_E_SCM_RPC_FAILURE";  // CO_E_SCM_RPC_FAILURE
              }
              if (error_code == -0x7ff7fffc) {
                return "CO_E_BAD_PATH";  // CO_E_BAD_PATH
              }
              if (error_code == -0x7ff7fffb) {
                return "CO_E_SERVER_EXEC_FAILURE";  // CO_E_SERVER_EXEC_FAILURE
              }
              if (error_code == -0x7ff7fffa) {
                return "CO_E_OBJSRV_RPC_FAILURE";  // CO_E_OBJSRV_RPC_FAILURE
              }
              if (error_code == -0x7ff7fff9) {
                return "MK_E_NO_NORMALIZED";  // MK_E_NO_NORMALIZED
              }
              if (error_code == -0x7ff7fff8) {
                return "CO_E_SERVER_STOPPING";  // CO_E_SERVER_STOPPING
              }
            }
            else {
              if (error_code == -0x7ff7fff0) {
                return "MEM_E_INVALID_LINK";  // MEM_E_INVALID_LINK
              }
              if (error_code == -0x7ff7ffef) {
                return "MEM_E_INVALID_SIZE";  // MEM_E_INVALID_SIZE
              }
              if (error_code == -0x7ff6ffff) {
                return "NTE_BAD_UID";  // NTE_BAD_UID
              }
              if (error_code == -0x7ff6fffe) {
                return "NTE_BAD_HASH";  // NTE_BAD_HASH
              }
              if (error_code == -0x7ff6fffd) {
                return "NTE_BAD_KEY";  // NTE_BAD_KEY
              }
              if (error_code == -0x7ff6fffc) {
                return "NTE_BAD_LEN";  // NTE_BAD_LEN
              }
            }
          }
          else {
            switch(error_code) {
            case -0x7ff6fffa:
              return "NTE_BAD_SIGNATURE";  // NTE_BAD_SIGNATURE
            case -0x7ff6fff9:
              return "NTE_BAD_VER";  // NTE_BAD_VER
            case -0x7ff6fff8:
              return "NTE_BAD_ALGID";  // NTE_BAD_ALGID
            case -0x7ff6fff7:
              return "NTE_BAD_FLAGS";  // NTE_BAD_FLAGS
            case -0x7ff6fff6:
              return "NTE_BAD_TYPE";  // NTE_BAD_TYPE
            case -0x7ff6fff5:
              return "NTE_BAD_KEY_STATE";  // NTE_BAD_KEY_STATE
            case -0x7ff6fff4:
              return "NTE_BAD_HASH_STATE";  // NTE_BAD_HASH_STATE
            case -0x7ff6fff3:
              return "NTE_NO_KEY";  // NTE_NO_KEY
            case -0x7ff6fff2:
              return "NTE_NO_MEMORY";  // NTE_NO_MEMORY
            case -0x7ff6fff1:
              return "NTE_EXISTS";  // NTE_EXISTS
            case -0x7ff6fff0:
              return "NTE_PERM";  // NTE_PERM
            case -0x7ff6ffef:
              return "NTE_NOT_FOUND";  // NTE_NOT_FOUND
            case -0x7ff6ffee:
              return "NTE_DOUBLE_ENCRYPT";  // NTE_DOUBLE_ENCRYPT
            }
          }
        }
        else if (error_code < -0x7ff6fcff) {
          if (error_code == -0x7ff6fd00) {
            return "SEC_E_INSUFFICIENT_MEMORY";  // SEC_E_INSUFFICIENT_MEMORY
          }
          switch(error_code) {
          case -0x7ff6ffec:
            return "NTE_BAD_PROV_TYPE";  // NTE_BAD_PROV_TYPE
          case -0x7ff6ffeb:
            return "NTE_BAD_PUBLIC_KEY";  // NTE_BAD_PUBLIC_KEY
          case -0x7ff6ffea:
            return "NTE_BAD_KEYSET";  // NTE_BAD_KEYSET
          case -0x7ff6ffe9:
            return "NTE_PROV_TYPE_NOT_DEF";  // NTE_PROV_TYPE_NOT_DEF
          case -0x7ff6ffe8:
            return "NTE_PROV_TYPE_ENTRY_BAD";  // NTE_PROV_TYPE_ENTRY_BAD
          case -0x7ff6ffe7:
            return "NTE_KEYSET_NOT_DEF";  // NTE_KEYSET_NOT_DEF
          case -0x7ff6ffe6:
            return "NTE_KEYSET_ENTRY_BAD";  // NTE_KEYSET_ENTRY_BAD
          case -0x7ff6ffe5:
            return "NTE_PROV_TYPE_NO_MATCH";  // NTE_PROV_TYPE_NO_MATCH
          case -0x7ff6ffe4:
            return "NTE_SIGNATURE_FILE_BAD";  // NTE_SIGNATURE_FILE_BAD
          case -0x7ff6ffe3:
            return "NTE_PROVIDER_DLL_FAIL";  // NTE_PROVIDER_DLL_FAIL
          case -0x7ff6ffe2:
            return "NTE_PROV_DLL_NOT_FOUND";  // NTE_PROV_DLL_NOT_FOUND
          case -0x7ff6ffe1:
            return "NTE_BAD_KEYSET_PARAM";  // NTE_BAD_KEYSET_PARAM
          case -0x7ff6ffe0:
            return "NTE_FAIL";  // NTE_FAIL
          case -0x7ff6ffdf:
            return "NTE_SYS_ERR";  // NTE_SYS_ERR
          case -0x7ff6ffde:
            return "NTE_SILENT_CONTEXT";  // NTE_SILENT_CONTEXT
          case -0x7ff6ffdd:
            return "NTE_TOKEN_KEYSET_STORAGE_FULL";  // NTE_TOKEN_KEYSET_STORAGE_FULL
          case -0x7ff6ffdc:
            return "NTE_TEMPORARY_PROFILE";  // NTE_TEMPORARY_PROFILE
          case -0x7ff6ffdb:
            return "NTE_FIXEDPARAMETER";  // NTE_FIXEDPARAMETER
          }
        }
        else {
          if (error_code == -0x7ff6fcff) {
            return "SEC_E_INVALID_HANDLE";  // SEC_E_INVALID_HANDLE
          }
          if (error_code == -0x7ff6fcfe) {
            return "SEC_E_UNSUPPORTED_FUNCTION";  // SEC_E_UNSUPPORTED_FUNCTION
          }
          if (error_code == -0x7ff6fcfd) {
            return "SEC_E_TARGET_UNKNOWN";  // SEC_E_TARGET_UNKNOWN
          }
          if (error_code == -0x7ff6fcfc) {
            return "SEC_E_INTERNAL_ERROR";  // SEC_E_INTERNAL_ERROR
          }
          if (error_code == -0x7ff6fcfb) {
            return "SEC_E_SECPKG_NOT_FOUND";  // SEC_E_SECPKG_NOT_FOUND
          }
          if (error_code == -0x7ff6fcfa) {
            return "SEC_E_NOT_OWNER";  // SEC_E_NOT_OWNER
          }
          if (error_code == -0x7ff6fcf9) {
            return "SEC_E_CANNOT_INSTALL";  // SEC_E_CANNOT_INSTALL
          }
          if (error_code == -0x7ff6fcf8) {
            return "SEC_E_INVALID_TOKEN";  // SEC_E_INVALID_TOKEN
          }
        }
      }
      else if (error_code < -0x7ff6effe) {
        if (error_code == -0x7ff6efff) {
          return "CRYPT_E_MSG_ERROR";  // CRYPT_E_MSG_ERROR
        }
        switch(error_code) {
        case -0x7ff6fcf6:
          return "SEC_E_QOP_NOT_SUPPORTED";  // SEC_E_QOP_NOT_SUPPORTED
        case -0x7ff6fcf5:
          return "SEC_E_NO_IMPERSONATION";  // SEC_E_NO_IMPERSONATION
        case -0x7ff6fcf4:
          return "SEC_E_LOGON_DENIED";  // SEC_E_LOGON_DENIED
        case -0x7ff6fcf3:
          return "SEC_E_UNKNOWN_CREDENTIALS";  // SEC_E_UNKNOWN_CREDENTIALS
        case -0x7ff6fcf2:
          return "SEC_E_NO_CREDENTIALS";  // SEC_E_NO_CREDENTIALS
        case -0x7ff6fcf1:
          return "SEC_E_MESSAGE_ALTERED";  // SEC_E_MESSAGE_ALTERED
        case -0x7ff6fcf0:
          return "SEC_E_OUT_OF_SEQUENCE";  // SEC_E_OUT_OF_SEQUENCE
        case -0x7ff6fcef:
          return "SEC_E_NO_AUTHENTICATING_AUTHORITY";  // SEC_E_NO_AUTHENTICATING_AUTHORITY
        case -0x7ff6fcea:
          return "SEC_E_BAD_PKGID";  // SEC_E_BAD_PKGID
        case -0x7ff6fce9:
          return "SEC_E_CONTEXT_EXPIRED";  // SEC_E_CONTEXT_EXPIRED
        case -0x7ff6fce8:
          return "SEC_E_INCOMPLETE_MESSAGE";  // SEC_E_INCOMPLETE_MESSAGE
        case -0x7ff6fce0:
          return "SEC_E_INCOMPLETE_CREDENTIALS";  // SEC_E_INCOMPLETE_CREDENTIALS
        case -0x7ff6fcdf:
          return "SEC_E_BUFFER_TOO_SMALL";  // SEC_E_BUFFER_TOO_SMALL
        case -0x7ff6fcde:
          return "SEC_E_WRONG_PRINCIPAL";  // SEC_E_WRONG_PRINCIPAL
        case -0x7ff6fcdc:
          return "SEC_E_TIME_SKEW";  // SEC_E_TIME_SKEW
        case -0x7ff6fcdb:
          return "SEC_E_UNTRUSTED_ROOT";  // SEC_E_UNTRUSTED_ROOT
        case -0x7ff6fcda:
          return "SEC_E_ILLEGAL_MESSAGE";  // SEC_E_ILLEGAL_MESSAGE
        case -0x7ff6fcd9:
          return "SEC_E_CERT_UNKNOWN";  // SEC_E_CERT_UNKNOWN
        case -0x7ff6fcd8:
          return "SEC_E_CERT_EXPIRED";  // SEC_E_CERT_EXPIRED
        case -0x7ff6fcd7:
          return "SEC_E_ENCRYPT_FAILURE";  // SEC_E_ENCRYPT_FAILURE
        case -0x7ff6fcd0:
          return "SEC_E_DECRYPT_FAILURE";  // SEC_E_DECRYPT_FAILURE
        case -0x7ff6fccf:
          return "SEC_E_ALGORITHM_MISMATCH";  // SEC_E_ALGORITHM_MISMATCH
        case -0x7ff6fcce:
          return "SEC_E_SECURITY_QOS_FAILED";  // SEC_E_SECURITY_QOS_FAILED
        case -0x7ff6fccd:
          return "SEC_E_UNFINISHED_CONTEXT_DELETED";  // SEC_E_UNFINISHED_CONTEXT_DELETED
        case -0x7ff6fccc:
          return "SEC_E_NO_TGT_REPLY";  // SEC_E_NO_TGT_REPLY
        case -0x7ff6fccb:
          return "SEC_E_NO_IP_ADDRESSES";  // SEC_E_NO_IP_ADDRESSES
        case -0x7ff6fcca:
          return "SEC_E_WRONG_CREDENTIAL_HANDLE";  // SEC_E_WRONG_CREDENTIAL_HANDLE
        case -0x7ff6fcc9:
          return "SEC_E_CRYPTO_SYSTEM_INVALID";  // SEC_E_CRYPTO_SYSTEM_INVALID
        case -0x7ff6fcc8:
          return "SEC_E_MAX_REFERRALS_EXCEEDED";  // SEC_E_MAX_REFERRALS_EXCEEDED
        case -0x7ff6fcc7:
          return "SEC_E_MUST_BE_KDC";  // SEC_E_MUST_BE_KDC
        case -0x7ff6fcc6:
          return "SEC_E_STRONG_CRYPTO_NOT_SUPPORTED";  // SEC_E_STRONG_CRYPTO_NOT_SUPPORTED
        case -0x7ff6fcc5:
          return "SEC_E_TOO_MANY_PRINCIPALS";  // SEC_E_TOO_MANY_PRINCIPALS
        case -0x7ff6fcc4:
          return "SEC_E_NO_PA_DATA";  // SEC_E_NO_PA_DATA
        case -0x7ff6fcc3:
          return "SEC_E_PKINIT_NAME_MISMATCH";  // SEC_E_PKINIT_NAME_MISMATCH
        case -0x7ff6fcc2:
          return "SEC_E_SMARTCARD_LOGON_REQUIRED";  // SEC_E_SMARTCARD_LOGON_REQUIRED
        case -0x7ff6fcc1:
          return "SEC_E_SHUTDOWN_IN_PROGRESS";  // SEC_E_SHUTDOWN_IN_PROGRESS
        case -0x7ff6fcc0:
          return "SEC_E_KDC_INVALID_REQUEST";  // SEC_E_KDC_INVALID_REQUEST
        case -0x7ff6fcbf:
          return "SEC_E_KDC_UNABLE_TO_REFER";  // SEC_E_KDC_UNABLE_TO_REFER
        case -0x7ff6fcbe:
          return "SEC_E_KDC_UNKNOWN_ETYPE";  // SEC_E_KDC_UNKNOWN_ETYPE
        case -0x7ff6fcbd:
          return "SEC_E_UNSUPPORTED_PREAUTH";  // SEC_E_UNSUPPORTED_PREAUTH
        case -0x7ff6fcbb:
          return "SEC_E_DELEGATION_REQUIRED";  // SEC_E_DELEGATION_REQUIRED
        case -0x7ff6fcba:
          return "SEC_E_BAD_BINDINGS";  // SEC_E_BAD_BINDINGS
        case -0x7ff6fcb9:
          return "SEC_E_MULTIPLE_ACCOUNTS";  // SEC_E_MULTIPLE_ACCOUNTS
        case -0x7ff6fcb8:
          return "SEC_E_NO_KERB_KEY";  // SEC_E_NO_KERB_KEY
        case -0x7ff6fcaf:
          return "SEC_E_SMARTCARD_CERT_REVOKED";  // SEC_E_SMARTCARD_CERT_REVOKED
        case -0x7ff6fcae:
          return "SEC_E_ISSUING_CA_UNTRUSTED";  // SEC_E_ISSUING_CA_UNTRUSTED
        case -0x7ff6fcad:
          return "SEC_E_REVOCATION_OFFLINE_C";  // SEC_E_REVOCATION_OFFLINE_C
        case -0x7ff6fcac:
          return "SEC_E_PKINIT_CLIENT_FAILURE";  // SEC_E_PKINIT_CLIENT_FAILURE
        case -0x7ff6fcab:
          return "SEC_E_SMARTCARD_CERT_EXPIRED";  // SEC_E_SMARTCARD_CERT_EXPIRED
        }
      }
      else {
        if (error_code == -0x7ff6effe) {
          return "CRYPT_E_UNKNOWN_ALGO";  // CRYPT_E_UNKNOWN_ALGO
        }
        if (error_code == -0x7ff6effd) {
          return "CRYPT_E_OID_FORMAT";  // CRYPT_E_OID_FORMAT
        }
        if (error_code == -0x7ff6effc) {
          return "CRYPT_E_INVALID_MSG_TYPE";  // CRYPT_E_INVALID_MSG_TYPE
        }
        if (error_code == -0x7ff6effb) {
          return "CRYPT_E_UNEXPECTED_ENCODING";  // CRYPT_E_UNEXPECTED_ENCODING
        }
        if (error_code == -0x7ff6effa) {
          return "CRYPT_E_AUTH_ATTR_MISSING";  // CRYPT_E_AUTH_ATTR_MISSING
        }
        if (error_code == -0x7ff6eff9) {
          return "CRYPT_E_HASH_VALUE";  // CRYPT_E_HASH_VALUE
        }
      }
    }
    else if (error_code < -0x7ff6cff1) {
      if (error_code == -0x7ff6cff2) {
        return "OSS_MEM_ERROR";  // OSS_MEM_ERROR
      }
      if (error_code < -0x7ff6dfeb) {
        if (error_code == -0x7ff6dfec) {
          return "CRYPT_E_NOT_IN_REVOCATION_DATABASE";  // CRYPT_E_NOT_IN_REVOCATION_DATABASE
        }
        if (error_code < -0x7ff6dff9) {
          if (error_code == -0x7ff6dffa) {
            return "CRYPT_E_NO_PROVIDER";  // CRYPT_E_NO_PROVIDER
          }
          if (error_code < -0x7ff6efef) {
            if (error_code == -0x7ff6eff0) {
              return "CRYPT_E_STREAM_MSG_NOT_READY";  // CRYPT_E_STREAM_MSG_NOT_READY
            }
            if (error_code == -0x7ff6eff7) {
              return "CRYPT_E_ALREADY_DECRYPTED";  // CRYPT_E_ALREADY_DECRYPTED
            }
            if (error_code == -0x7ff6eff6) {
              return "CRYPT_E_NOT_DECRYPTED";  // CRYPT_E_NOT_DECRYPTED
            }
            if (error_code == -0x7ff6eff5) {
              return "CRYPT_E_RECIPIENT_NOT_FOUND";  // CRYPT_E_RECIPIENT_NOT_FOUND
            }
            if (error_code == -0x7ff6eff4) {
              return "CRYPT_E_CONTROL_TYPE";  // CRYPT_E_CONTROL_TYPE
            }
            if (error_code == -0x7ff6eff3) {
              return "CRYPT_E_ISSUER_SERIALNUMBER";  // CRYPT_E_ISSUER_SERIALNUMBER
            }
            if (error_code == -0x7ff6eff2) {
              return "CRYPT_E_SIGNER_NOT_FOUND";  // CRYPT_E_SIGNER_NOT_FOUND
            }
            if (error_code == -0x7ff6eff1) {
              return "CRYPT_E_ATTRIBUTES_MISSING";  // CRYPT_E_ATTRIBUTES_MISSING
            }
          }
          else {
            if (error_code == -0x7ff6efef) {
              return "CRYPT_E_STREAM_INSUFFICIENT_DATA";  // CRYPT_E_STREAM_INSUFFICIENT_DATA
            }
            if (error_code == -0x7ff6dfff) {
              return "CRYPT_E_BAD_LEN";  // CRYPT_E_BAD_LEN
            }
            if (error_code == -0x7ff6dffe) {
              return "CRYPT_E_BAD_ENCODE";  // CRYPT_E_BAD_ENCODE
            }
            if (error_code == -0x7ff6dffd) {
              return "CRYPT_E_FILE_ERROR";  // CRYPT_E_FILE_ERROR
            }
            if (error_code == -0x7ff6dffc) {
              return "CRYPT_E_NOT_FOUND";  // CRYPT_E_NOT_FOUND
            }
            if (error_code == -0x7ff6dffb) {
              return "CRYPT_E_EXISTS";  // CRYPT_E_EXISTS
            }
          }
        }
        else {
          switch(error_code) {
          case -0x7ff6dff9:
            return "CRYPT_E_SELF_SIGNED";  // CRYPT_E_SELF_SIGNED
          case -0x7ff6dff8:
            return "CRYPT_E_DELETED_PREV";  // CRYPT_E_DELETED_PREV
          case -0x7ff6dff7:
            return "CRYPT_E_NO_MATCH";  // CRYPT_E_NO_MATCH
          case -0x7ff6dff6:
            return "CRYPT_E_UNEXPECTED_MSG_TYPE";  // CRYPT_E_UNEXPECTED_MSG_TYPE
          case -0x7ff6dff5:
            return "CRYPT_E_NO_KEY_PROPERTY";  // CRYPT_E_NO_KEY_PROPERTY
          case -0x7ff6dff4:
            return "CRYPT_E_NO_DECRYPT_CERT";  // CRYPT_E_NO_DECRYPT_CERT
          case -0x7ff6dff3:
            return "CRYPT_E_BAD_MSG";  // CRYPT_E_BAD_MSG
          case -0x7ff6dff2:
            return "CRYPT_E_NO_SIGNER";  // CRYPT_E_NO_SIGNER
          case -0x7ff6dff1:
            return "CRYPT_E_PENDING_CLOSE";  // CRYPT_E_PENDING_CLOSE
          case -0x7ff6dff0:
            return "CRYPT_E_REVOKED";  // CRYPT_E_REVOKED
          case -0x7ff6dfef:
            return "CRYPT_E_NO_REVOCATION_DLL";  // CRYPT_E_NO_REVOCATION_DLL
          case -0x7ff6dfee:
            return "CRYPT_E_NO_REVOCATION_CHECK";  // CRYPT_E_NO_REVOCATION_CHECK
          case -0x7ff6dfed:
            return "CRYPT_E_REVOCATION_OFFLINE";  // CRYPT_E_REVOCATION_OFFLINE
          }
        }
      }
      else if (error_code < -0x7ff6cfff) {
        if (error_code == -0x7ff6d000) {
          return "CRYPT_E_OSS_ERROR";  // CRYPT_E_OSS_ERROR
        }
        switch(error_code) {
        case -0x7ff6dfe0:
          return "CRYPT_E_INVALID_NUMERIC_STRING";  // CRYPT_E_INVALID_NUMERIC_STRING
        case -0x7ff6dfdf:
          return "CRYPT_E_INVALID_PRINTABLE_STRING";  // CRYPT_E_INVALID_PRINTABLE_STRING
        case -0x7ff6dfde:
          return "CRYPT_E_INVALID_IA5_STRING";  // CRYPT_E_INVALID_IA5_STRING
        case -0x7ff6dfdd:
          return "CRYPT_E_INVALID_X500_STRING";  // CRYPT_E_INVALID_X500_STRING
        case -0x7ff6dfdc:
          return "CRYPT_E_NOT_CHAR_STRING";  // CRYPT_E_NOT_CHAR_STRING
        case -0x7ff6dfdb:
          return "CRYPT_E_FILERESIZED";  // CRYPT_E_FILERESIZED
        case -0x7ff6dfda:
          return "CRYPT_E_SECURITY_SETTINGS";  // CRYPT_E_SECURITY_SETTINGS
        case -0x7ff6dfd9:
          return "CRYPT_E_NO_VERIFY_USAGE_DLL";  // CRYPT_E_NO_VERIFY_USAGE_DLL
        case -0x7ff6dfd8:
          return "CRYPT_E_NO_VERIFY_USAGE_CHECK";  // CRYPT_E_NO_VERIFY_USAGE_CHECK
        case -0x7ff6dfd7:
          return "CRYPT_E_VERIFY_USAGE_OFFLINE";  // CRYPT_E_VERIFY_USAGE_OFFLINE
        case -0x7ff6dfd6:
          return "CRYPT_E_NOT_IN_CTL";  // CRYPT_E_NOT_IN_CTL
        case -0x7ff6dfd5:
          return "CRYPT_E_NO_TRUSTED_SIGNER";  // CRYPT_E_NO_TRUSTED_SIGNER
        case -0x7ff6dfd4:
          return "CRYPT_E_MISSING_PUBKEY_PARA";  // CRYPT_E_MISSING_PUBKEY_PARA
        }
      }
      else {
        switch(error_code) {
        case -0x7ff6cfff:
          return "OSS_MORE_BUF";  // OSS_MORE_BUF
        case -0x7ff6cffe:
          return "OSS_NEGATIVE_UINTEGER";  // OSS_NEGATIVE_UINTEGER
        case -0x7ff6cffd:
          return "OSS_PDU_RANGE";  // OSS_PDU_RANGE
        case -0x7ff6cffc:
          return "OSS_MORE_INPUT";  // OSS_MORE_INPUT
        case -0x7ff6cffb:
          return "OSS_DATA_ERROR";  // OSS_DATA_ERROR
        case -0x7ff6cffa:
          return "OSS_BAD_ARG";  // OSS_BAD_ARG
        case -0x7ff6cff9:
          return "OSS_BAD_VERSION";  // OSS_BAD_VERSION
        case -0x7ff6cff8:
          return "OSS_OUT_MEMORY";  // OSS_OUT_MEMORY
        case -0x7ff6cff7:
          return "OSS_PDU_MISMATCH";  // OSS_PDU_MISMATCH
        case -0x7ff6cff6:
          return "OSS_LIMITED";  // OSS_LIMITED
        case -0x7ff6cff5:
          return "OSS_BAD_PTR";  // OSS_BAD_PTR
        case -0x7ff6cff4:
          return "OSS_BAD_TIME";  // OSS_BAD_TIME
        case -0x7ff6cff3:
          return "OSS_INDEFINITE_NOT_SUPPORTED";  // OSS_INDEFINITE_NOT_SUPPORTED
        }
      }
    }
    else if (error_code < -0x7ff6ceff) {
      if (error_code == -0x7ff6cf00) {
        return "CRYPT_E_ASN1_ERROR";  // CRYPT_E_ASN1_ERROR
      }
      switch(error_code) {
      case -0x7ff6cff1:
        return "OSS_BAD_TABLE";  // OSS_BAD_TABLE
      case -0x7ff6cff0:
        return "OSS_TOO_LONG";  // OSS_TOO_LONG
      case -0x7ff6cfef:
        return "OSS_CONSTRAINT_VIOLATED";  // OSS_CONSTRAINT_VIOLATED
      case -0x7ff6cfee:
        return "OSS_FATAL_ERROR";  // OSS_FATAL_ERROR
      case -0x7ff6cfed:
        return "OSS_ACCESS_SERIALIZATION_ERROR";  // OSS_ACCESS_SERIALIZATION_ERROR
      case -0x7ff6cfec:
        return "OSS_NULL_TBL";  // OSS_NULL_TBL
      case -0x7ff6cfeb:
        return "OSS_NULL_FCN";  // OSS_NULL_FCN
      case -0x7ff6cfea:
        return "OSS_BAD_ENCRULES";  // OSS_BAD_ENCRULES
      case -0x7ff6cfe9:
        return "OSS_UNAVAIL_ENCRULES";  // OSS_UNAVAIL_ENCRULES
      case -0x7ff6cfe8:
        return "OSS_CANT_OPEN_TRACE_WINDOW";  // OSS_CANT_OPEN_TRACE_WINDOW
      case -0x7ff6cfe7:
        return "OSS_UNIMPLEMENTED";  // OSS_UNIMPLEMENTED
      case -0x7ff6cfe6:
        return "OSS_OID_DLL_NOT_LINKED";  // OSS_OID_DLL_NOT_LINKED
      case -0x7ff6cfe5:
        return "OSS_CANT_OPEN_TRACE_FILE";  // OSS_CANT_OPEN_TRACE_FILE
      case -0x7ff6cfe4:
        return "OSS_TRACE_FILE_ALREADY_OPEN";  // OSS_TRACE_FILE_ALREADY_OPEN
      case -0x7ff6cfe3:
        return "OSS_TABLE_MISMATCH";  // OSS_TABLE_MISMATCH
      case -0x7ff6cfe2:
        return "OSS_TYPE_NOT_SUPPORTED";  // OSS_TYPE_NOT_SUPPORTED
      case -0x7ff6cfe1:
        return "OSS_REAL_DLL_NOT_LINKED";  // OSS_REAL_DLL_NOT_LINKED
      case -0x7ff6cfe0:
        return "OSS_REAL_CODE_NOT_LINKED";  // OSS_REAL_CODE_NOT_LINKED
      case -0x7ff6cfdf:
        return "OSS_OUT_OF_RANGE";  // OSS_OUT_OF_RANGE
      case -0x7ff6cfde:
        return "OSS_COPIER_DLL_NOT_LINKED";  // OSS_COPIER_DLL_NOT_LINKED
      case -0x7ff6cfdd:
        return "OSS_CONSTRAINT_DLL_NOT_LINKED";  // OSS_CONSTRAINT_DLL_NOT_LINKED
      case -0x7ff6cfdc:
        return "OSS_COMPARATOR_DLL_NOT_LINKED";  // OSS_COMPARATOR_DLL_NOT_LINKED
      case -0x7ff6cfdb:
        return "OSS_COMPARATOR_CODE_NOT_LINKED";  // OSS_COMPARATOR_CODE_NOT_LINKED
      case -0x7ff6cfda:
        return "OSS_MEM_MGR_DLL_NOT_LINKED";  // OSS_MEM_MGR_DLL_NOT_LINKED
      case -0x7ff6cfd9:
        return "OSS_PDV_DLL_NOT_LINKED";  // OSS_PDV_DLL_NOT_LINKED
      case -0x7ff6cfd8:
        return "OSS_PDV_CODE_NOT_LINKED";  // OSS_PDV_CODE_NOT_LINKED
      case -0x7ff6cfd7:
        return "OSS_API_DLL_NOT_LINKED";  // OSS_API_DLL_NOT_LINKED
      case -0x7ff6cfd6:
        return "OSS_BERDER_DLL_NOT_LINKED";  // OSS_BERDER_DLL_NOT_LINKED
      case -0x7ff6cfd5:
        return "OSS_PER_DLL_NOT_LINKED";  // OSS_PER_DLL_NOT_LINKED
      case -0x7ff6cfd4:
        return "OSS_OPEN_TYPE_ERROR";  // OSS_OPEN_TYPE_ERROR
      case -0x7ff6cfd3:
        return "OSS_MUTEX_NOT_CREATED";  // OSS_MUTEX_NOT_CREATED
      case -0x7ff6cfd2:
        return "OSS_CANT_CLOSE_TRACE_FILE";  // OSS_CANT_CLOSE_TRACE_FILE
      }
    }
    else if (error_code < -0x7ff6cecc) {
      if (error_code == -0x7ff6cecd) {
        return "CRYPT_E_ASN1_PDU_TYPE";  // CRYPT_E_ASN1_PDU_TYPE
      }
      switch(error_code) {
      case -0x7ff6ceff:
        return "CRYPT_E_ASN1_INTERNAL";  // CRYPT_E_ASN1_INTERNAL
      case -0x7ff6cefe:
        return "CRYPT_E_ASN1_EOD";  // CRYPT_E_ASN1_EOD
      case -0x7ff6cefd:
        return "CRYPT_E_ASN1_CORRUPT";  // CRYPT_E_ASN1_CORRUPT
      case -0x7ff6cefc:
        return "CRYPT_E_ASN1_LARGE";  // CRYPT_E_ASN1_LARGE
      case -0x7ff6cefb:
        return "CRYPT_E_ASN1_CONSTRAINT";  // CRYPT_E_ASN1_CONSTRAINT
      case -0x7ff6cefa:
        return "CRYPT_E_ASN1_MEMORY";  // CRYPT_E_ASN1_MEMORY
      case -0x7ff6cef9:
        return "CRYPT_E_ASN1_OVERFLOW";  // CRYPT_E_ASN1_OVERFLOW
      case -0x7ff6cef8:
        return "CRYPT_E_ASN1_BADPDU";  // CRYPT_E_ASN1_BADPDU
      case -0x7ff6cef7:
        return "CRYPT_E_ASN1_BADARGS";  // CRYPT_E_ASN1_BADARGS
      case -0x7ff6cef6:
        return "CRYPT_E_ASN1_BADREAL";  // CRYPT_E_ASN1_BADREAL
      case -0x7ff6cef5:
        return "CRYPT_E_ASN1_BADTAG";  // CRYPT_E_ASN1_BADTAG
      case -0x7ff6cef4:
        return "CRYPT_E_ASN1_CHOICE";  // CRYPT_E_ASN1_CHOICE
      case -0x7ff6cef3:
        return "CRYPT_E_ASN1_RULE";  // CRYPT_E_ASN1_RULE
      case -0x7ff6cef2:
        return "CRYPT_E_ASN1_UTF8";  // CRYPT_E_ASN1_UTF8
      }
    }
    else {
      if (error_code == -0x7ff6cecc) {
        return "CRYPT_E_ASN1_NYI";  // CRYPT_E_ASN1_NYI
      }
      if (error_code == -0x7ff6cdff) {
        return "CRYPT_E_ASN1_EXTENDED";  // CRYPT_E_ASN1_EXTENDED
      }
      if (error_code == -0x7ff6cdfe) {
        return "CRYPT_E_ASN1_NOEOD";  // CRYPT_E_ASN1_NOEOD
      }
      if (error_code == -0x7ff6bfff) {
        return "CERTSRV_E_BAD_REQUESTSUBJECT";  // CERTSRV_E_BAD_REQUESTSUBJECT
      }
      if (error_code == -0x7ff6bffe) {
        return "CERTSRV_E_NO_REQUEST";  // CERTSRV_E_NO_REQUEST
      }
      if (error_code == -0x7ff6bffd) {
        return "CERTSRV_E_BAD_REQUESTSTATUS";  // CERTSRV_E_BAD_REQUESTSTATUS
      }
      if (error_code == -0x7ff6bffc) {
        return "CERTSRV_E_PROPERTY_EMPTY";  // CERTSRV_E_PROPERTY_EMPTY
      }
    }
  }
  else if (error_code < -0x7ff6b7ff) {
    if (error_code == -0x7ff6b800) {
      return "CERTSRV_E_UNSUPPORTED_CERT_TYPE";  // CERTSRV_E_UNSUPPORTED_CERT_TYPE
    }
    switch(error_code) {
    case -0x7ff6bffa:
      return "CERTSRV_E_SERVER_SUSPENDED";  // CERTSRV_E_SERVER_SUSPENDED
    case -0x7ff6bff9:
      return "CERTSRV_E_ENCODING_LENGTH";  // CERTSRV_E_ENCODING_LENGTH
    case -0x7ff6bff8:
      return "CERTSRV_E_ROLECONFLICT";  // CERTSRV_E_ROLECONFLICT
    case -0x7ff6bff7:
      return "CERTSRV_E_RESTRICTEDOFFICER";  // CERTSRV_E_RESTRICTEDOFFICER
    case -0x7ff6bff6:
      return "CERTSRV_E_KEY_ARCHIVAL_NOT_CONFIGURED";  // CERTSRV_E_KEY_ARCHIVAL_NOT_CONFIGURED
    case -0x7ff6bff5:
      return "CERTSRV_E_NO_VALID_KRA";  // CERTSRV_E_NO_VALID_KRA
    case -0x7ff6bff4:
      return "CERTSRV_E_BAD_REQUEST_KEY_ARCHIVAL";  // CERTSRV_E_BAD_REQUEST_KEY_ARCHIVAL
    case -0x7ff6bff3:
      return "CERTSRV_E_NO_CAADMIN_DEFINED";  // CERTSRV_E_NO_CAADMIN_DEFINED
    case -0x7ff6bff2:
      return "CERTSRV_E_BAD_RENEWAL_CERT_ATTRIBUTE";  // CERTSRV_E_BAD_RENEWAL_CERT_ATTRIBUTE
    case -0x7ff6bff1:
      return "CERTSRV_E_NO_DB_SESSIONS";  // CERTSRV_E_NO_DB_SESSIONS
    case -0x7ff6bff0:
      return "CERTSRV_E_ALIGNMENT_FAULT";  // CERTSRV_E_ALIGNMENT_FAULT
    case -0x7ff6bfef:
      return "CERTSRV_E_ENROLL_DENIED";  // CERTSRV_E_ENROLL_DENIED
    case -0x7ff6bfee:
      return "CERTSRV_E_TEMPLATE_DENIED";  // CERTSRV_E_TEMPLATE_DENIED
    }
  }
  else if (error_code < -0x7ff6afff) {
    if (error_code == -0x7ff6b000) {
      return "XENROLL_E_KEY_NOT_EXPORTABLE";  // XENROLL_E_KEY_NOT_EXPORTABLE
    }
    switch(error_code) {
    case -0x7ff6b7ff:
      return "CERTSRV_E_NO_CERT_TYPE";  // CERTSRV_E_NO_CERT_TYPE
    case -0x7ff6b7fe:
      return "CERTSRV_E_TEMPLATE_CONFLICT";  // CERTSRV_E_TEMPLATE_CONFLICT
    case -0x7ff6b7fd:
      return "CERTSRV_E_SUBJECT_ALT_NAME_REQUIRED";  // CERTSRV_E_SUBJECT_ALT_NAME_REQUIRED
    case -0x7ff6b7fc:
      return "CERTSRV_E_ARCHIVED_KEY_REQUIRED";  // CERTSRV_E_ARCHIVED_KEY_REQUIRED
    case -0x7ff6b7fb:
      return "CERTSRV_E_SMIME_REQUIRED";  // CERTSRV_E_SMIME_REQUIRED
    case -0x7ff6b7fa:
      return "CERTSRV_E_BAD_RENEWAL_SUBJECT";  // CERTSRV_E_BAD_RENEWAL_SUBJECT
    case -0x7ff6b7f9:
      return "CERTSRV_E_BAD_TEMPLATE_VERSION";  // CERTSRV_E_BAD_TEMPLATE_VERSION
    case -0x7ff6b7f8:
      return "CERTSRV_E_TEMPLATE_POLICY_REQUIRED";  // CERTSRV_E_TEMPLATE_POLICY_REQUIRED
    case -0x7ff6b7f7:
      return "CERTSRV_E_SIGNATURE_POLICY_REQUIRED";  // CERTSRV_E_SIGNATURE_POLICY_REQUIRED
    case -0x7ff6b7f6:
      return "CERTSRV_E_SIGNATURE_COUNT";  // CERTSRV_E_SIGNATURE_COUNT
    case -0x7ff6b7f5:
      return "CERTSRV_E_SIGNATURE_REJECTED";  // CERTSRV_E_SIGNATURE_REJECTED
    case -0x7ff6b7f4:
      return "CERTSRV_E_ISSUANCE_POLICY_REQUIRED";  // CERTSRV_E_ISSUANCE_POLICY_REQUIRED
    case -0x7ff6b7f3:
      return "CERTSRV_E_SUBJECT_UPN_REQUIRED";  // CERTSRV_E_SUBJECT_UPN_REQUIRED
    case -0x7ff6b7f2:
      return "CERTSRV_E_SUBJECT_DIRECTORY_GUID_REQUIRED";  // CERTSRV_E_SUBJECT_DIRECTORY_GUID_REQUIRED
    case -0x7ff6b7f1:
      return "CERTSRV_E_SUBJECT_DNS_REQUIRED";  // CERTSRV_E_SUBJECT_DNS_REQUIRED
    case -0x7ff6b7f0:
      return "CERTSRV_E_ARCHIVED_KEY_UNEXPECTED";  // CERTSRV_E_ARCHIVED_KEY_UNEXPECTED
    case -0x7ff6b7ef:
      return "CERTSRV_E_KEY_LENGTH";  // CERTSRV_E_KEY_LENGTH
    }
  }
  else if (error_code < 0x5dd) {
    if (error_code == 0x5dc) {
switchD_14000356c_caseD_800705dc:
      return "ERROR_EVENTLOG_FILE_CORRUPT";  // ERROR_EVENTLOG_FILE_CORRUPT
    }
    if (error_code < -0x7787ee7e) {
      if (error_code == -0x7787ee7f) {
        return "DMUS_E_LOADER_BADPATH";  // DMUS_E_LOADER_BADPATH
      }
      if (error_code < -0x7feafe76) {
        if (error_code == -0x7feafe77) {
          return "DVERR_NOCALLBACK";  // DVERR_NOCALLBACK
        }
        if (error_code < -0x7fefffd9) {
          if (error_code == -0x7fefffda) {
            return "SCARD_E_NO_FILE";  // SCARD_E_NO_FILE
          }
          if (error_code < -0x7ff0fdf5) {
            if (error_code == -0x7ff0fdf6) {
              return "SPAPI_E_NO_INF";  // SPAPI_E_NO_INF
            }
            if (error_code < -0x7ff4fff7) {
              if (error_code == -0x7ff4fff8) {
                return "DIGSIG_E_CRYPTO";  // DIGSIG_E_CRYPTO
              }
              if (error_code < -0x7ff68ff6) {
                if (error_code == -0x7ff68ff7) {
                  return "MSSIPOTF_E_TABLES_OVERLAP";  // MSSIPOTF_E_TABLES_OVERLAP
                }
                if (error_code < -0x7ff69fef) {
                  if (error_code == -0x7ff69ff0) {
                    return "TRUST_E_BAD_DIGEST";  // TRUST_E_BAD_DIGEST
                  }
                  if (error_code < -0x7ff69ffe) {
                    if (error_code == -0x7ff69fff) {
                      return "TRUST_E_SYSTEM_ERROR";  // TRUST_E_SYSTEM_ERROR
                    }
                    if (error_code == -0x7ff6afff) {
                      return "XENROLL_E_CANNOT_ADD_ROOT_CERT";  // XENROLL_E_CANNOT_ADD_ROOT_CERT
                    }
                    if (error_code == -0x7ff6affe) {
                      return "XENROLL_E_RESPONSE_KA_HASH_NOT_FOUND";  // XENROLL_E_RESPONSE_KA_HASH_NOT_FOUND
                    }
                    if (error_code == -0x7ff6affd) {
                      return "XENROLL_E_RESPONSE_UNEXPECTED_KA_HASH";  // XENROLL_E_RESPONSE_UNEXPECTED_KA_HASH
                    }
                    if (error_code == -0x7ff6affc) {
                      return "XENROLL_E_RESPONSE_KA_HASH_MISMATCH";  // XENROLL_E_RESPONSE_KA_HASH_MISMATCH
                    }
                    if (error_code == -0x7ff6affb) {
                      return "XENROLL_E_KEYSPEC_SMIME_MISMATCH";  // XENROLL_E_KEYSPEC_SMIME_MISMATCH
                    }
                  }
                  else {
                    if (error_code == -0x7ff69ffe) {
                      return "TRUST_E_NO_SIGNER_CERT";  // TRUST_E_NO_SIGNER_CERT
                    }
                    if (error_code == -0x7ff69ffd) {
                      return "TRUST_E_COUNTER_SIGNER";  // TRUST_E_COUNTER_SIGNER
                    }
                    if (error_code == -0x7ff69ffc) {
                      return "TRUST_E_CERT_SIGNATURE";  // TRUST_E_CERT_SIGNATURE
                    }
                    if (error_code == -0x7ff69ffb) {
                      return "TRUST_E_TIME_STAMP";  // TRUST_E_TIME_STAMP
                    }
                  }
                }
                else if (error_code < -0x7ff68ffb) {
                  if (error_code == -0x7ff68ffc) {
                    return "MSSIPOTF_E_BAD_MAGICNUMBER";  // MSSIPOTF_E_BAD_MAGICNUMBER
                  }
                  if (error_code == -0x7ff69fe7) {
                    return "TRUST_E_BASIC_CONSTRAINTS";  // TRUST_E_BASIC_CONSTRAINTS
                  }
                  if (error_code == -0x7ff69fe2) {
                    return "TRUST_E_FINANCIAL_CRITERIA";  // TRUST_E_FINANCIAL_CRITERIA
                  }
                  if (error_code == -0x7ff68fff) {
                    return "MSSIPOTF_E_OUTOFMEMRANGE";  // MSSIPOTF_E_OUTOFMEMRANGE
                  }
                  if (error_code == -0x7ff68ffe) {
                    return "MSSIPOTF_E_CANTGETOBJECT";  // MSSIPOTF_E_CANTGETOBJECT
                  }
                  if (error_code == -0x7ff68ffd) {
                    return "MSSIPOTF_E_NOHEADTABLE";  // MSSIPOTF_E_NOHEADTABLE
                  }
                }
                else {
                  if (error_code == -0x7ff68ffb) {
                    return "MSSIPOTF_E_BAD_OFFSET_TABLE";  // MSSIPOTF_E_BAD_OFFSET_TABLE
                  }
                  if (error_code == -0x7ff68ffa) {
                    return "MSSIPOTF_E_TABLE_TAGORDER";  // MSSIPOTF_E_TABLE_TAGORDER
                  }
                  if (error_code == -0x7ff68ff9) {
                    return "MSSIPOTF_E_TABLE_LONGWORD";  // MSSIPOTF_E_TABLE_LONGWORD
                  }
                  if (error_code == -0x7ff68ff8) {
                    return "MSSIPOTF_E_BAD_FIRST_TABLE_PLACEMENT";  // MSSIPOTF_E_BAD_FIRST_TABLE_PLACEMENT
                  }
                }
              }
              else if (error_code < -0x7ff4fffe) {
                if (error_code == -0x7ff4ffff) {
                  return "TRUST_E_PROVIDER_UNKNOWN";  // TRUST_E_PROVIDER_UNKNOWN
                }
                switch(error_code) {
                case -0x7ff68ff6:
                  return "MSSIPOTF_E_TABLE_PADBYTES";  // MSSIPOTF_E_TABLE_PADBYTES
                case -0x7ff68ff5:
                  return "MSSIPOTF_E_FILETOOSMALL";  // MSSIPOTF_E_FILETOOSMALL
                case -0x7ff68ff4:
                  return "MSSIPOTF_E_TABLE_CHECKSUM";  // MSSIPOTF_E_TABLE_CHECKSUM
                case -0x7ff68ff3:
                  return "MSSIPOTF_E_FILE_CHECKSUM";  // MSSIPOTF_E_FILE_CHECKSUM
                case -0x7ff68ff0:
                  return "MSSIPOTF_E_FAILED_POLICY";  // MSSIPOTF_E_FAILED_POLICY
                case -0x7ff68fef:
                  return "MSSIPOTF_E_FAILED_HINTS_CHECK";  // MSSIPOTF_E_FAILED_HINTS_CHECK
                case -0x7ff68fee:
                  return "MSSIPOTF_E_NOT_OPENTYPE";  // MSSIPOTF_E_NOT_OPENTYPE
                case -0x7ff68fed:
                  return "MSSIPOTF_E_FILE";  // MSSIPOTF_E_FILE
                case -0x7ff68fec:
                  return "MSSIPOTF_E_CRYPT";  // MSSIPOTF_E_CRYPT
                case -0x7ff68feb:
                  return "MSSIPOTF_E_BADVERSION";  // MSSIPOTF_E_BADVERSION
                case -0x7ff68fea:
                  return "MSSIPOTF_E_DSIG_STRUCTURE";  // MSSIPOTF_E_DSIG_STRUCTURE
                case -0x7ff68fe9:
                  return "MSSIPOTF_E_PCONST_CHECK";  // MSSIPOTF_E_PCONST_CHECK
                case -0x7ff68fe8:
                  return "MSSIPOTF_E_STRUCTURE";  // MSSIPOTF_E_STRUCTURE
                }
              }
              else {
                if (error_code == -0x7ff4fffe) {
                  return "TRUST_E_ACTION_UNKNOWN";  // TRUST_E_ACTION_UNKNOWN
                }
                if (error_code == -0x7ff4fffd) {
                  return "TRUST_E_SUBJECT_FORM_UNKNOWN";  // TRUST_E_SUBJECT_FORM_UNKNOWN
                }
                if (error_code == -0x7ff4fffc) {
                  return "TRUST_E_SUBJECT_NOT_TRUSTED";  // TRUST_E_SUBJECT_NOT_TRUSTED
                }
                if (error_code == -0x7ff4fffb) {
                  return "DIGSIG_E_ENCODE";  // DIGSIG_E_ENCODE
                }
                if (error_code == -0x7ff4fffa) {
                  return "DIGSIG_E_DECODE";  // DIGSIG_E_DECODE
                }
                if (error_code == -0x7ff4fff9) {
                  return "DIGSIG_E_EXTENSIBILITY";  // DIGSIG_E_EXTENSIBILITY
                }
              }
            }
            else if (error_code < -0x7ff4feed) {
              if (error_code == -0x7ff4feee) {
                return "CERT_E_UNTRUSTEDCA";  // CERT_E_UNTRUSTEDCA
              }
              if (error_code < -0x7ff4fef8) {
                if (error_code == -0x7ff4fef9) {
                  return "CERT_E_ISSUERCHAINING";  // CERT_E_ISSUERCHAINING
                }
                if (error_code < -0x7ff4fefd) {
                  if (error_code == -0x7ff4fefe) {
                    return "CERT_E_VALIDITYPERIODNESTING";  // CERT_E_VALIDITYPERIODNESTING
                  }
                  if (error_code == -0x7ff4fff7) {
                    return "PERSIST_E_SIZEDEFINITE";  // PERSIST_E_SIZEDEFINITE
                  }
                  if (error_code == -0x7ff4fff6) {
                    return "PERSIST_E_SIZEINDEFINITE";  // PERSIST_E_SIZEINDEFINITE
                  }
                  if (error_code == -0x7ff4fff5) {
                    return "PERSIST_E_NOTSELFSIZING";  // PERSIST_E_NOTSELFSIZING
                  }
                  if (error_code == -0x7ff4ff00) {
                    return "TRUST_E_NOSIGNATURE";  // TRUST_E_NOSIGNATURE
                  }
                  if (error_code == -0x7ff4feff) {
                    return "CERT_E_EXPIRED";  // CERT_E_EXPIRED
                  }
                }
                else {
                  if (error_code == -0x7ff4fefd) {
                    return "CERT_E_ROLE";  // CERT_E_ROLE
                  }
                  if (error_code == -0x7ff4fefc) {
                    return "CERT_E_PATHLENCONST";  // CERT_E_PATHLENCONST
                  }
                  if (error_code == -0x7ff4fefb) {
                    return "CERT_E_CRITICAL";  // CERT_E_CRITICAL
                  }
                  if (error_code == -0x7ff4fefa) {
                    return "CERT_E_PURPOSE";  // CERT_E_PURPOSE
                  }
                }
              }
              else {
                switch(error_code) {
                case -0x7ff4fef8:
                  return "CERT_E_MALFORMED";  // CERT_E_MALFORMED
                case -0x7ff4fef7:
                  return "CERT_E_UNTRUSTEDROOT";  // CERT_E_UNTRUSTEDROOT
                case -0x7ff4fef6:
                  return "CERT_E_CHAINING";  // CERT_E_CHAINING
                case -0x7ff4fef5:
                  return "TRUST_E_FAIL";  // TRUST_E_FAIL
                case -0x7ff4fef4:
                  return "CERT_E_REVOKED";  // CERT_E_REVOKED
                case -0x7ff4fef3:
                  return "CERT_E_UNTRUSTEDTESTROOT";  // CERT_E_UNTRUSTEDTESTROOT
                case -0x7ff4fef2:
                  return "CERT_E_REVOCATION_FAILURE";  // CERT_E_REVOCATION_FAILURE
                case -0x7ff4fef1:
                  return "CERT_E_CN_NO_MATCH";  // CERT_E_CN_NO_MATCH
                case -0x7ff4fef0:
                  return "CERT_E_WRONG_USAGE";  // CERT_E_WRONG_USAGE
                case -0x7ff4feef:
                  return "TRUST_E_EXPLICIT_DISTRUST";  // TRUST_E_EXPLICIT_DISTRUST
                }
              }
            }
            else if (error_code < -0x7ff0fdff) {
              if (error_code == -0x7ff0fe00) {
                return "SPAPI_E_NO_ASSOCIATED_CLASS";  // SPAPI_E_NO_ASSOCIATED_CLASS
              }
              if (error_code < -0x7ff0fffc) {
                if (error_code == -0x7ff0fffd) {
                  return "SPAPI_E_GENERAL_SYNTAX";  // SPAPI_E_GENERAL_SYNTAX
                }
                if (error_code == -0x7ff4feed) {
                  return "CERT_E_INVALID_POLICY";  // CERT_E_INVALID_POLICY
                }
                if (error_code == -0x7ff4feec) {
                  return "CERT_E_INVALID_NAME";  // CERT_E_INVALID_NAME
                }
                if (error_code == -0x7ff10000) {
                  return "SPAPI_E_EXPECTED_SECTION_NAME";  // SPAPI_E_EXPECTED_SECTION_NAME
                }
                if (error_code == -0x7ff0ffff) {
                  return "SPAPI_E_BAD_SECTION_NAME_LINE";  // SPAPI_E_BAD_SECTION_NAME_LINE
                }
                if (error_code == -0x7ff0fffe) {
                  return "SPAPI_E_SECTION_NAME_TOO_LONG";  // SPAPI_E_SECTION_NAME_TOO_LONG
                }
              }
              else {
                if (error_code == -0x7ff0ff00) {
                  return "SPAPI_E_WRONG_INF_STYLE";  // SPAPI_E_WRONG_INF_STYLE
                }
                if (error_code == -0x7ff0feff) {
                  return "SPAPI_E_SECTION_NOT_FOUND";  // SPAPI_E_SECTION_NOT_FOUND
                }
                if (error_code == -0x7ff0fefe) {
                  return "SPAPI_E_LINE_NOT_FOUND";  // SPAPI_E_LINE_NOT_FOUND
                }
                if (error_code == -0x7ff0fefd) {
                  return "SPAPI_E_NO_BACKUP";  // SPAPI_E_NO_BACKUP
                }
              }
            }
            else {
              if (error_code == -0x7ff0fdff) {
                return "SPAPI_E_CLASS_MISMATCH";  // SPAPI_E_CLASS_MISMATCH
              }
              if (error_code == -0x7ff0fdfe) {
                return "SPAPI_E_DUPLICATE_FOUND";  // SPAPI_E_DUPLICATE_FOUND
              }
              if (error_code == -0x7ff0fdfd) {
                return "SPAPI_E_NO_DRIVER_SELECTED";  // SPAPI_E_NO_DRIVER_SELECTED
              }
              if (error_code == -0x7ff0fdfc) {
                return "SPAPI_E_KEY_DOES_NOT_EXIST";  // SPAPI_E_KEY_DOES_NOT_EXIST
              }
              if (error_code == -0x7ff0fdfb) {
                return "SPAPI_E_INVALID_DEVINST_NAME";  // SPAPI_E_INVALID_DEVINST_NAME
              }
              if (error_code == -0x7ff0fdfa) {
                return "SPAPI_E_INVALID_CLASS";  // SPAPI_E_INVALID_CLASS
              }
              if (error_code == -0x7ff0fdf9) {
                return "SPAPI_E_DEVINST_ALREADY_EXISTS";  // SPAPI_E_DEVINST_ALREADY_EXISTS
              }
              if (error_code == -0x7ff0fdf8) {
                return "SPAPI_E_DEVINFO_NOT_REGISTERED";  // SPAPI_E_DEVINFO_NOT_REGISTERED
              }
              if (error_code == -0x7ff0fdf7) {
                return "SPAPI_E_INVALID_REG_PROPERTY";  // SPAPI_E_INVALID_REG_PROPERTY
              }
            }
          }
          else if (error_code < -0x7ff0efff) {
            if (error_code == -0x7ff0f000) {
              return "SPAPI_E_ERROR_NOT_INSTALLED";  // SPAPI_E_ERROR_NOT_INSTALLED
            }
            switch(error_code) {
            case -0x7ff0fdf5:
              return "SPAPI_E_NO_SUCH_DEVINST";  // SPAPI_E_NO_SUCH_DEVINST
            case -0x7ff0fdf4:
              return "SPAPI_E_CANT_LOAD_CLASS_ICON";  // SPAPI_E_CANT_LOAD_CLASS_ICON
            case -0x7ff0fdf3:
              return "SPAPI_E_INVALID_CLASS_INSTALLER";  // SPAPI_E_INVALID_CLASS_INSTALLER
            case -0x7ff0fdf2:
              return "SPAPI_E_DI_DO_DEFAULT";  // SPAPI_E_DI_DO_DEFAULT
            case -0x7ff0fdf1:
              return "SPAPI_E_DI_NOFILECOPY";  // SPAPI_E_DI_NOFILECOPY
            case -0x7ff0fdf0:
              return "SPAPI_E_INVALID_HWPROFILE";  // SPAPI_E_INVALID_HWPROFILE
            case -0x7ff0fdef:
              return "SPAPI_E_NO_DEVICE_SELECTED";  // SPAPI_E_NO_DEVICE_SELECTED
            case -0x7ff0fdee:
              return "SPAPI_E_DEVINFO_LIST_LOCKED";  // SPAPI_E_DEVINFO_LIST_LOCKED
            case -0x7ff0fded:
              return "SPAPI_E_DEVINFO_DATA_LOCKED";  // SPAPI_E_DEVINFO_DATA_LOCKED
            case -0x7ff0fdec:
              return "SPAPI_E_DI_BAD_PATH";  // SPAPI_E_DI_BAD_PATH
            case -0x7ff0fdeb:
              return "SPAPI_E_NO_CLASSINSTALL_PARAMS";  // SPAPI_E_NO_CLASSINSTALL_PARAMS
            case -0x7ff0fdea:
              return "SPAPI_E_FILEQUEUE_LOCKED";  // SPAPI_E_FILEQUEUE_LOCKED
            case -0x7ff0fde9:
              return "SPAPI_E_BAD_SERVICE_INSTALLSECT";  // SPAPI_E_BAD_SERVICE_INSTALLSECT
            case -0x7ff0fde8:
              return "SPAPI_E_NO_CLASS_DRIVER_LIST";  // SPAPI_E_NO_CLASS_DRIVER_LIST
            case -0x7ff0fde7:
              return "SPAPI_E_NO_ASSOCIATED_SERVICE";  // SPAPI_E_NO_ASSOCIATED_SERVICE
            case -0x7ff0fde6:
              return "SPAPI_E_NO_DEFAULT_DEVICE_INTERFACE";  // SPAPI_E_NO_DEFAULT_DEVICE_INTERFACE
            case -0x7ff0fde5:
              return "SPAPI_E_DEVICE_INTERFACE_ACTIVE";  // SPAPI_E_DEVICE_INTERFACE_ACTIVE
            case -0x7ff0fde4:
              return "SPAPI_E_DEVICE_INTERFACE_REMOVED";  // SPAPI_E_DEVICE_INTERFACE_REMOVED
            case -0x7ff0fde3:
              return "SPAPI_E_BAD_INTERFACE_INSTALLSECT";  // SPAPI_E_BAD_INTERFACE_INSTALLSECT
            case -0x7ff0fde2:
              return "SPAPI_E_NO_SUCH_INTERFACE_CLASS";  // SPAPI_E_NO_SUCH_INTERFACE_CLASS
            case -0x7ff0fde1:
              return "SPAPI_E_INVALID_REFERENCE_STRING";  // SPAPI_E_INVALID_REFERENCE_STRING
            case -0x7ff0fde0:
              return "SPAPI_E_INVALID_MACHINENAME";  // SPAPI_E_INVALID_MACHINENAME
            case -0x7ff0fddf:
              return "SPAPI_E_REMOTE_COMM_FAILURE";  // SPAPI_E_REMOTE_COMM_FAILURE
            case -0x7ff0fdde:
              return "SPAPI_E_MACHINE_UNAVAILABLE";  // SPAPI_E_MACHINE_UNAVAILABLE
            case -0x7ff0fddd:
              return "SPAPI_E_NO_CONFIGMGR_SERVICES";  // SPAPI_E_NO_CONFIGMGR_SERVICES
            case -0x7ff0fddc:
              return "SPAPI_E_INVALID_PROPPAGE_PROVIDER";  // SPAPI_E_INVALID_PROPPAGE_PROVIDER
            case -0x7ff0fddb:
              return "SPAPI_E_NO_SUCH_DEVICE_INTERFACE";  // SPAPI_E_NO_SUCH_DEVICE_INTERFACE
            case -0x7ff0fdda:
              return "SPAPI_E_DI_POSTPROCESSING_REQUIRED";  // SPAPI_E_DI_POSTPROCESSING_REQUIRED
            case -0x7ff0fdd9:
              return "SPAPI_E_INVALID_COINSTALLER";  // SPAPI_E_INVALID_COINSTALLER
            case -0x7ff0fdd8:
              return "SPAPI_E_NO_COMPAT_DRIVERS";  // SPAPI_E_NO_COMPAT_DRIVERS
            case -0x7ff0fdd7:
              return "SPAPI_E_NO_DEVICE_ICON";  // SPAPI_E_NO_DEVICE_ICON
            case -0x7ff0fdd6:
              return "SPAPI_E_INVALID_INF_LOGCONFIG";  // SPAPI_E_INVALID_INF_LOGCONFIG
            case -0x7ff0fdd5:
              return "SPAPI_E_DI_DONT_INSTALL";  // SPAPI_E_DI_DONT_INSTALL
            case -0x7ff0fdd4:
              return "SPAPI_E_INVALID_FILTER_DRIVER";  // SPAPI_E_INVALID_FILTER_DRIVER
            case -0x7ff0fdd3:
              return "SPAPI_E_NON_WINDOWS_NT_DRIVER";  // SPAPI_E_NON_WINDOWS_NT_DRIVER
            case -0x7ff0fdd2:
              return "SPAPI_E_NON_WINDOWS_DRIVER";  // SPAPI_E_NON_WINDOWS_DRIVER
            case -0x7ff0fdd1:
              return "SPAPI_E_NO_CATALOG_FOR_OEM_INF";  // SPAPI_E_NO_CATALOG_FOR_OEM_INF
            case -0x7ff0fdd0:
              return "SPAPI_E_DEVINSTALL_QUEUE_NONNATIVE";  // SPAPI_E_DEVINSTALL_QUEUE_NONNATIVE
            case -0x7ff0fdcf:
              return "SPAPI_E_NOT_DISABLEABLE";  // SPAPI_E_NOT_DISABLEABLE
            case -0x7ff0fdce:
              return "SPAPI_E_CANT_REMOVE_DEVINST";  // SPAPI_E_CANT_REMOVE_DEVINST
            case -0x7ff0fdcd:
              return "SPAPI_E_INVALID_TARGET";  // SPAPI_E_INVALID_TARGET
            case -0x7ff0fdcc:
              return "SPAPI_E_DRIVER_NONNATIVE";  // SPAPI_E_DRIVER_NONNATIVE
            case -0x7ff0fdcb:
              return "SPAPI_E_IN_WOW64";  // SPAPI_E_IN_WOW64
            case -0x7ff0fdca:
              return "SPAPI_E_SET_SYSTEM_RESTORE_POINT";  // SPAPI_E_SET_SYSTEM_RESTORE_POINT
            case -0x7ff0fdc9:
              return "SPAPI_E_INCORRECTLY_COPIED_INF";  // SPAPI_E_INCORRECTLY_COPIED_INF
            case -0x7ff0fdc8:
              return "SPAPI_E_SCE_DISABLED";  // SPAPI_E_SCE_DISABLED
            }
          }
          else {
            switch(error_code) {
            case -0x7fefffff:
              return "SCARD_F_INTERNAL_ERROR";  // SCARD_F_INTERNAL_ERROR
            case -0x7feffffe:
              return "SCARD_E_CANCELLED";  // SCARD_E_CANCELLED
            case -0x7feffffd:
              return "SCARD_E_INVALID_HANDLE";  // SCARD_E_INVALID_HANDLE
            case -0x7feffffc:
              return "SCARD_E_INVALID_PARAMETER";  // SCARD_E_INVALID_PARAMETER
            case -0x7feffffb:
              return "SCARD_E_INVALID_TARGET";  // SCARD_E_INVALID_TARGET
            case -0x7feffffa:
              return "SCARD_E_NO_MEMORY";  // SCARD_E_NO_MEMORY
            case -0x7feffff9:
              return "SCARD_F_WAITED_TOO_LONG";  // SCARD_F_WAITED_TOO_LONG
            case -0x7feffff8:
              return "SCARD_E_INSUFFICIENT_BUFFER";  // SCARD_E_INSUFFICIENT_BUFFER
            case -0x7feffff7:
              return "SCARD_E_UNKNOWN_READER";  // SCARD_E_UNKNOWN_READER
            case -0x7feffff6:
              return "SCARD_E_TIMEOUT";  // SCARD_E_TIMEOUT
            case -0x7feffff5:
              return "SCARD_E_SHARING_VIOLATION";  // SCARD_E_SHARING_VIOLATION
            case -0x7feffff4:
              return "SCARD_E_NO_SMARTCARD";  // SCARD_E_NO_SMARTCARD
            case -0x7feffff3:
              return "SCARD_E_UNKNOWN_CARD";  // SCARD_E_UNKNOWN_CARD
            case -0x7feffff2:
              return "SCARD_E_CANT_DISPOSE";  // SCARD_E_CANT_DISPOSE
            case -0x7feffff1:
              return "SCARD_E_PROTO_MISMATCH";  // SCARD_E_PROTO_MISMATCH
            case -0x7feffff0:
              return "SCARD_E_NOT_READY";  // SCARD_E_NOT_READY
            case -0x7fefffef:
              return "SCARD_E_INVALID_VALUE";  // SCARD_E_INVALID_VALUE
            case -0x7fefffee:
              return "SCARD_E_SYSTEM_CANCELLED";  // SCARD_E_SYSTEM_CANCELLED
            case -0x7fefffed:
              return "SCARD_F_COMM_ERROR";  // SCARD_F_COMM_ERROR
            case -0x7fefffec:
              return "SCARD_F_UNKNOWN_ERROR";  // SCARD_F_UNKNOWN_ERROR
            case -0x7fefffeb:
              return "SCARD_E_INVALID_ATR";  // SCARD_E_INVALID_ATR
            case -0x7fefffea:
              return "SCARD_E_NOT_TRANSACTED";  // SCARD_E_NOT_TRANSACTED
            case -0x7fefffe9:
              return "SCARD_E_READER_UNAVAILABLE";  // SCARD_E_READER_UNAVAILABLE
            case -0x7fefffe8:
              return "SCARD_P_SHUTDOWN";  // SCARD_P_SHUTDOWN
            case -0x7fefffe7:
              return "SCARD_E_PCI_TOO_SMALL";  // SCARD_E_PCI_TOO_SMALL
            case -0x7fefffe6:
              return "SCARD_E_READER_UNSUPPORTED";  // SCARD_E_READER_UNSUPPORTED
            case -0x7fefffe5:
              return "SCARD_E_DUPLICATE_READER";  // SCARD_E_DUPLICATE_READER
            case -0x7fefffe4:
              return "SCARD_E_CARD_UNSUPPORTED";  // SCARD_E_CARD_UNSUPPORTED
            case -0x7fefffe3:
              return "SCARD_E_NO_SERVICE";  // SCARD_E_NO_SERVICE
            case -0x7fefffe2:
              return "SCARD_E_SERVICE_STOPPED";  // SCARD_E_SERVICE_STOPPED
            case -0x7fefffe1:
              return "SCARD_E_UNEXPECTED";  // SCARD_E_UNEXPECTED
            case -0x7fefffe0:
              return "SCARD_E_ICC_INSTALLATION";  // SCARD_E_ICC_INSTALLATION
            case -0x7fefffdf:
              return "SCARD_E_ICC_CREATEORDER";  // SCARD_E_ICC_CREATEORDER
            case -0x7fefffde:
              return "SCARD_E_UNSUPPORTED_FEATURE";  // SCARD_E_UNSUPPORTED_FEATURE
            case -0x7fefffdd:
              return "SCARD_E_DIR_NOT_FOUND";  // SCARD_E_DIR_NOT_FOUND
            case -0x7fefffdc:
              return "SCARD_E_FILE_NOT_FOUND";  // SCARD_E_FILE_NOT_FOUND
            case -0x7fefffdb:
              return "SCARD_E_NO_DIR";  // SCARD_E_NO_DIR
            }
          }
        }
        else if (error_code < -0x7feefba5) {
          if (error_code == -0x7feefba6) {
            return "COMADMIN_E_FILE_PARTITION_DUPLICATE_FILES";  // COMADMIN_E_FILE_PARTITION_DUPLICATE_FILES
          }
          if (error_code < -0x7feefbe2) {
            if (error_code == -0x7feefbe3) {
              return "COMADMIN_E_DLLLOADFAILED";  // COMADMIN_E_DLLLOADFAILED
            }
            if (error_code < -0x7feefbfe) {
              if (error_code == -0x7feefbff) {
                return "COMADMIN_E_OBJECTERRORS";  // COMADMIN_E_OBJECTERRORS
              }
              if (error_code < -0x7fefff9a) {
                if (error_code == -0x7fefff9b) {
                  return "SCARD_W_UNSUPPORTED_CARD";  // SCARD_W_UNSUPPORTED_CARD
                }
                switch(error_code) {
                case -0x7fefffd9:
                  return "SCARD_E_NO_ACCESS";  // SCARD_E_NO_ACCESS
                case -0x7fefffd8:
                  return "SCARD_E_WRITE_TOO_MANY";  // SCARD_E_WRITE_TOO_MANY
                case -0x7fefffd7:
                  return "SCARD_E_BAD_SEEK";  // SCARD_E_BAD_SEEK
                case -0x7fefffd6:
                  return "SCARD_E_INVALID_CHV";  // SCARD_E_INVALID_CHV
                case -0x7fefffd5:
                  return "SCARD_E_UNKNOWN_RES_MNG";  // SCARD_E_UNKNOWN_RES_MNG
                case -0x7fefffd4:
                  return "SCARD_E_NO_SUCH_CERTIFICATE";  // SCARD_E_NO_SUCH_CERTIFICATE
                case -0x7fefffd3:
                  return "SCARD_E_CERTIFICATE_UNAVAILABLE";  // SCARD_E_CERTIFICATE_UNAVAILABLE
                case -0x7fefffd2:
                  return "SCARD_E_NO_READERS_AVAILABLE";  // SCARD_E_NO_READERS_AVAILABLE
                case -0x7fefffd1:
                  return "SCARD_E_COMM_DATA_LOST";  // SCARD_E_COMM_DATA_LOST
                case -0x7fefffd0:
                  return "SCARD_E_NO_KEY_CONTAINER";  // SCARD_E_NO_KEY_CONTAINER
                }
              }
              else {
                switch(error_code) {
                case -0x7fefff9a:
                  return "SCARD_W_UNRESPONSIVE_CARD";  // SCARD_W_UNRESPONSIVE_CARD
                case -0x7fefff99:
                  return "SCARD_W_UNPOWERED_CARD";  // SCARD_W_UNPOWERED_CARD
                case -0x7fefff98:
                  return "SCARD_W_RESET_CARD";  // SCARD_W_RESET_CARD
                case -0x7fefff97:
                  return "SCARD_W_REMOVED_CARD";  // SCARD_W_REMOVED_CARD
                case -0x7fefff96:
                  return "SCARD_W_SECURITY_VIOLATION";  // SCARD_W_SECURITY_VIOLATION
                case -0x7fefff95:
                  return "SCARD_W_WRONG_CHV";  // SCARD_W_WRONG_CHV
                case -0x7fefff94:
                  return "SCARD_W_CHV_BLOCKED";  // SCARD_W_CHV_BLOCKED
                case -0x7fefff93:
                  return "SCARD_W_EOF";  // SCARD_W_EOF
                case -0x7fefff92:
                  return "SCARD_W_CANCELLED_BY_USER";  // SCARD_W_CANCELLED_BY_USER
                case -0x7fefff91:
                  return "SCARD_W_CARD_NOT_AUTHENTICATED";  // SCARD_W_CARD_NOT_AUTHENTICATED
                }
              }
            }
            else {
              switch(error_code) {
              case -0x7feefbfe:
                return "COMADMIN_E_OBJECTINVALID";  // COMADMIN_E_OBJECTINVALID
              case -0x7feefbfd:
                return "COMADMIN_E_KEYMISSING";  // COMADMIN_E_KEYMISSING
              case -0x7feefbfc:
                return "COMADMIN_E_ALREADYINSTALLED";  // COMADMIN_E_ALREADYINSTALLED
              case -0x7feefbf9:
                return "COMADMIN_E_APP_FILE_WRITEFAIL";  // COMADMIN_E_APP_FILE_WRITEFAIL
              case -0x7feefbf8:
                return "COMADMIN_E_APP_FILE_READFAIL";  // COMADMIN_E_APP_FILE_READFAIL
              case -0x7feefbf7:
                return "COMADMIN_E_APP_FILE_VERSION";  // COMADMIN_E_APP_FILE_VERSION
              case -0x7feefbf6:
                return "COMADMIN_E_BADPATH";  // COMADMIN_E_BADPATH
              case -0x7feefbf5:
                return "COMADMIN_E_APPLICATIONEXISTS";  // COMADMIN_E_APPLICATIONEXISTS
              case -0x7feefbf4:
                return "COMADMIN_E_ROLEEXISTS";  // COMADMIN_E_ROLEEXISTS
              case -0x7feefbf3:
                return "COMADMIN_E_CANTCOPYFILE";  // COMADMIN_E_CANTCOPYFILE
              case -0x7feefbf1:
                return "COMADMIN_E_NOUSER";  // COMADMIN_E_NOUSER
              case -0x7feefbf0:
                return "COMADMIN_E_INVALIDUSERIDS";  // COMADMIN_E_INVALIDUSERIDS
              case -0x7feefbef:
                return "COMADMIN_E_NOREGISTRYCLSID";  // COMADMIN_E_NOREGISTRYCLSID
              case -0x7feefbee:
                return "COMADMIN_E_BADREGISTRYPROGID";  // COMADMIN_E_BADREGISTRYPROGID
              case -0x7feefbed:
                return "COMADMIN_E_AUTHENTICATIONLEVEL";  // COMADMIN_E_AUTHENTICATIONLEVEL
              case -0x7feefbec:
                return "COMADMIN_E_USERPASSWDNOTVALID";  // COMADMIN_E_USERPASSWDNOTVALID
              case -0x7feefbe8:
                return "COMADMIN_E_CLSIDORIIDMISMATCH";  // COMADMIN_E_CLSIDORIIDMISMATCH
              case -0x7feefbe7:
                return "COMADMIN_E_REMOTEINTERFACE";  // COMADMIN_E_REMOTEINTERFACE
              case -0x7feefbe6:
                return "COMADMIN_E_DLLREGISTERSERVER";  // COMADMIN_E_DLLREGISTERSERVER
              case -0x7feefbe5:
                return "COMADMIN_E_NOSERVERSHARE";  // COMADMIN_E_NOSERVERSHARE
              }
            }
          }
          else {
            switch(error_code) {
            case -0x7feefbe2:
              return "COMADMIN_E_BADREGISTRYLIBID";  // COMADMIN_E_BADREGISTRYLIBID
            case -0x7feefbe1:
              return "COMADMIN_E_APPDIRNOTFOUND";  // COMADMIN_E_APPDIRNOTFOUND
            case -0x7feefbdd:
              return "COMADMIN_E_REGISTRARFAILED";  // COMADMIN_E_REGISTRARFAILED
            case -0x7feefbdc:
              return "COMADMIN_E_COMPFILE_DOESNOTEXIST";  // COMADMIN_E_COMPFILE_DOESNOTEXIST
            case -0x7feefbdb:
              return "COMADMIN_E_COMPFILE_LOADDLLFAIL";  // COMADMIN_E_COMPFILE_LOADDLLFAIL
            case -0x7feefbda:
              return "COMADMIN_E_COMPFILE_GETCLASSOBJ";  // COMADMIN_E_COMPFILE_GETCLASSOBJ
            case -0x7feefbd9:
              return "COMADMIN_E_COMPFILE_CLASSNOTAVAIL";  // COMADMIN_E_COMPFILE_CLASSNOTAVAIL
            case -0x7feefbd8:
              return "COMADMIN_E_COMPFILE_BADTLB";  // COMADMIN_E_COMPFILE_BADTLB
            case -0x7feefbd7:
              return "COMADMIN_E_COMPFILE_NOTINSTALLABLE";  // COMADMIN_E_COMPFILE_NOTINSTALLABLE
            case -0x7feefbd6:
              return "COMADMIN_E_NOTCHANGEABLE";  // COMADMIN_E_NOTCHANGEABLE
            case -0x7feefbd5:
              return "COMADMIN_E_NOTDELETEABLE";  // COMADMIN_E_NOTDELETEABLE
            case -0x7feefbd4:
              return "COMADMIN_E_SESSION";  // COMADMIN_E_SESSION
            case -0x7feefbd3:
              return "COMADMIN_E_COMP_MOVE_LOCKED";  // COMADMIN_E_COMP_MOVE_LOCKED
            case -0x7feefbd2:
              return "COMADMIN_E_COMP_MOVE_BAD_DEST";  // COMADMIN_E_COMP_MOVE_BAD_DEST
            case -0x7feefbd0:
              return "COMADMIN_E_REGISTERTLB";  // COMADMIN_E_REGISTERTLB
            case -0x7feefbcd:
              return "COMADMIN_E_SYSTEMAPP";  // COMADMIN_E_SYSTEMAPP
            case -0x7feefbcc:
              return "COMADMIN_E_COMPFILE_NOREGISTRAR";  // COMADMIN_E_COMPFILE_NOREGISTRAR
            case -0x7feefbcb:
              return "COMADMIN_E_COREQCOMPINSTALLED";  // COMADMIN_E_COREQCOMPINSTALLED
            case -0x7feefbca:
              return "COMADMIN_E_SERVICENOTINSTALLED";  // COMADMIN_E_SERVICENOTINSTALLED
            case -0x7feefbc9:
              return "COMADMIN_E_PROPERTYSAVEFAILED";  // COMADMIN_E_PROPERTYSAVEFAILED
            case -0x7feefbc8:
              return "COMADMIN_E_OBJECTEXISTS";  // COMADMIN_E_OBJECTEXISTS
            case -0x7feefbc7:
              return "COMADMIN_E_COMPONENTEXISTS";  // COMADMIN_E_COMPONENTEXISTS
            case -0x7feefbc5:
              return "COMADMIN_E_REGFILE_CORRUPT";  // COMADMIN_E_REGFILE_CORRUPT
            case -0x7feefbc4:
              return "COMADMIN_E_PROPERTY_OVERFLOW";  // COMADMIN_E_PROPERTY_OVERFLOW
            case -0x7feefbc2:
              return "COMADMIN_E_NOTINREGISTRY";  // COMADMIN_E_NOTINREGISTRY
            case -0x7feefbc1:
              return "COMADMIN_E_OBJECTNOTPOOLABLE";  // COMADMIN_E_OBJECTNOTPOOLABLE
            case -0x7feefbba:
              return "COMADMIN_E_APPLID_MATCHES_CLSID";  // COMADMIN_E_APPLID_MATCHES_CLSID
            case -0x7feefbb9:
              return "COMADMIN_E_ROLE_DOES_NOT_EXIST";  // COMADMIN_E_ROLE_DOES_NOT_EXIST
            case -0x7feefbb8:
              return "COMADMIN_E_START_APP_NEEDS_COMPONENTS";  // COMADMIN_E_START_APP_NEEDS_COMPONENTS
            case -0x7feefbb7:
              return "COMADMIN_E_REQUIRES_DIFFERENT_PLATFORM";  // COMADMIN_E_REQUIRES_DIFFERENT_PLATFORM
            case -0x7feefbb6:
              return "COMADMIN_E_CAN_NOT_EXPORT_APP_PROXY";  // COMADMIN_E_CAN_NOT_EXPORT_APP_PROXY
            case -0x7feefbb5:
              return "COMADMIN_E_CAN_NOT_START_APP";  // COMADMIN_E_CAN_NOT_START_APP
            case -0x7feefbb4:
              return "COMADMIN_E_CAN_NOT_EXPORT_SYS_APP";  // COMADMIN_E_CAN_NOT_EXPORT_SYS_APP
            case -0x7feefbb3:
              return "COMADMIN_E_CANT_SUBSCRIBE_TO_COMPONENT";  // COMADMIN_E_CANT_SUBSCRIBE_TO_COMPONENT
            case -0x7feefbb2:
              return "COMADMIN_E_EVENTCLASS_CANT_BE_SUBSCRIBER";  // COMADMIN_E_EVENTCLASS_CANT_BE_SUBSCRIBER
            case -0x7feefbb1:
              return "COMADMIN_E_LIB_APP_PROXY_INCOMPATIBLE";  // COMADMIN_E_LIB_APP_PROXY_INCOMPATIBLE
            case -0x7feefbb0:
              return "COMADMIN_E_BASE_PARTITION_ONLY";  // COMADMIN_E_BASE_PARTITION_ONLY
            case -0x7feefbaf:
              return "COMADMIN_E_START_APP_DISABLED";  // COMADMIN_E_START_APP_DISABLED
            case -0x7feefba9:
              return "COMADMIN_E_CAT_DUPLICATE_PARTITION_NAME";  // COMADMIN_E_CAT_DUPLICATE_PARTITION_NAME
            case -0x7feefba8:
              return "COMADMIN_E_CAT_INVALID_PARTITION_NAME";  // COMADMIN_E_CAT_INVALID_PARTITION_NAME
            case -0x7feefba7:
              return "COMADMIN_E_CAT_PARTITION_IN_USE";  // COMADMIN_E_CAT_PARTITION_IN_USE
            }
          }
        }
        else if (error_code < -0x7feef7e1) {
          if (error_code == -0x7feef7e2) {
            return "COMADMIN_E_COMP_MOVE_PRIVATE";  // COMADMIN_E_COMP_MOVE_PRIVATE
          }
          if (error_code < -0x7feef8fe) {
            if (error_code == -0x7feef8ff) {
              return "MSDTC_E_DUPLICATE_RESOURCE";  // MSDTC_E_DUPLICATE_RESOURCE
            }
            if (error_code < -0x7feefb7c) {
              if (error_code == -0x7feefb7d) {
                return "COMADMIN_E_CAT_UNACCEPTABLEBITNESS";  // COMADMIN_E_CAT_UNACCEPTABLEBITNESS
              }
              if (error_code < -0x7feefb8b) {
                if (error_code == -0x7feefb8c) {
                  return "COMADMIN_E_REGDB_SYSTEMERR";  // COMADMIN_E_REGDB_SYSTEMERR
                }
                if (error_code == -0x7feefba5) {
                  return "COMADMIN_E_CAT_IMPORTED_COMPONENTS_NOT_ALLOWED";  // COMADMIN_E_CAT_IMPORTED_COMPONENTS_NOT_ALLOWED
                }
                if (error_code == -0x7feefba4) {
                  return "COMADMIN_E_AMBIGUOUS_APPLICATION_NAME";  // COMADMIN_E_AMBIGUOUS_APPLICATION_NAME
                }
                if (error_code == -0x7feefba3) {
                  return "COMADMIN_E_AMBIGUOUS_PARTITION_NAME";  // COMADMIN_E_AMBIGUOUS_PARTITION_NAME
                }
                if (error_code == -0x7feefb8e) {
                  return "COMADMIN_E_REGDB_NOTINITIALIZED";  // COMADMIN_E_REGDB_NOTINITIALIZED
                }
                if (error_code == -0x7feefb8d) {
                  return "COMADMIN_E_REGDB_NOTOPEN";  // COMADMIN_E_REGDB_NOTOPEN
                }
              }
              else {
                if (error_code == -0x7feefb8b) {
                  return "COMADMIN_E_REGDB_ALREADYRUNNING";  // COMADMIN_E_REGDB_ALREADYRUNNING
                }
                if (error_code == -0x7feefb80) {
                  return "COMADMIN_E_MIG_VERSIONNOTSUPPORTED";  // COMADMIN_E_MIG_VERSIONNOTSUPPORTED
                }
                if (error_code == -0x7feefb7f) {
                  return "COMADMIN_E_MIG_SCHEMANOTFOUND";  // COMADMIN_E_MIG_SCHEMANOTFOUND
                }
                if (error_code == -0x7feefb7e) {
                  return "COMADMIN_E_CAT_BITNESSMISMATCH";  // COMADMIN_E_CAT_BITNESSMISMATCH
                }
              }
            }
            else if (error_code < -0x7feef9fd) {
              if (error_code == -0x7feef9fe) {
                return "COMQC_E_QUEUING_SERVICE_NOT_AVAILABLE";  // COMQC_E_QUEUING_SERVICE_NOT_AVAILABLE
              }
              if (error_code == -0x7feefb7c) {
                return "COMADMIN_E_CAT_WRONGAPPBITNESS";  // COMADMIN_E_CAT_WRONGAPPBITNESS
              }
              if (error_code == -0x7feefb7b) {
                return "COMADMIN_E_CAT_PAUSE_RESUME_NOT_SUPPORTED";  // COMADMIN_E_CAT_PAUSE_RESUME_NOT_SUPPORTED
              }
              if (error_code == -0x7feefb7a) {
                return "COMADMIN_E_CAT_SERVERFAULT";  // COMADMIN_E_CAT_SERVERFAULT
              }
              if (error_code == -0x7feefa00) {
                return "COMQC_E_APPLICATION_NOT_QUEUED";  // COMQC_E_APPLICATION_NOT_QUEUED
              }
              if (error_code == -0x7feef9ff) {
                return "COMQC_E_NO_QUEUEABLE_INTERFACES";  // COMQC_E_NO_QUEUEABLE_INTERFACES
              }
            }
            else {
              if (error_code == -0x7feef9fd) {
                return "COMQC_E_NO_IPERSISTSTREAM";  // COMQC_E_NO_IPERSISTSTREAM
              }
              if (error_code == -0x7feef9fc) {
                return "COMQC_E_BAD_MESSAGE";  // COMQC_E_BAD_MESSAGE
              }
              if (error_code == -0x7feef9fb) {
                return "COMQC_E_UNAUTHENTICATED";  // COMQC_E_UNAUTHENTICATED
              }
              if (error_code == -0x7feef9fa) {
                return "COMQC_E_UNTRUSTED_ENQUEUER";  // COMQC_E_UNTRUSTED_ENQUEUER
              }
            }
          }
          else {
            switch(error_code) {
            case -0x7feef7f8:
              return "COMADMIN_E_OBJECT_PARENT_MISSING";  // COMADMIN_E_OBJECT_PARENT_MISSING
            case -0x7feef7f7:
              return "COMADMIN_E_OBJECT_DOES_NOT_EXIST";  // COMADMIN_E_OBJECT_DOES_NOT_EXIST
            case -0x7feef7f6:
              return "COMADMIN_E_APP_NOT_RUNNING";  // COMADMIN_E_APP_NOT_RUNNING
            case -0x7feef7f5:
              return "COMADMIN_E_INVALID_PARTITION";  // COMADMIN_E_INVALID_PARTITION
            case -0x7feef7f3:
              return "COMADMIN_E_SVCAPP_NOT_POOLABLE_OR_RECYCLABLE";  // COMADMIN_E_SVCAPP_NOT_POOLABLE_OR_RECYCLABLE
            case -0x7feef7f2:
              return "COMADMIN_E_USER_IN_SET";  // COMADMIN_E_USER_IN_SET
            case -0x7feef7f1:
              return "COMADMIN_E_CANTRECYCLELIBRARYAPPS";  // COMADMIN_E_CANTRECYCLELIBRARYAPPS
            case -0x7feef7ef:
              return "COMADMIN_E_CANTRECYCLESERVICEAPPS";  // COMADMIN_E_CANTRECYCLESERVICEAPPS
            case -0x7feef7ee:
              return "COMADMIN_E_PROCESSALREADYRECYCLED";  // COMADMIN_E_PROCESSALREADYRECYCLED
            case -0x7feef7ed:
              return "COMADMIN_E_PAUSEDPROCESSMAYNOTBERECYCLED";  // COMADMIN_E_PAUSEDPROCESSMAYNOTBERECYCLED
            case -0x7feef7ec:
              return "COMADMIN_E_CANTMAKEINPROCSERVICE";  // COMADMIN_E_CANTMAKEINPROCSERVICE
            case -0x7feef7eb:
              return "COMADMIN_E_PROGIDINUSEBYCLSID";  // COMADMIN_E_PROGIDINUSEBYCLSID
            case -0x7feef7ea:
              return "COMADMIN_E_DEFAULT_PARTITION_NOT_IN_SET";  // COMADMIN_E_DEFAULT_PARTITION_NOT_IN_SET
            case -0x7feef7e9:
              return "COMADMIN_E_RECYCLEDPROCESSMAYNOTBEPAUSED";  // COMADMIN_E_RECYCLEDPROCESSMAYNOTBEPAUSED
            case -0x7feef7e8:
              return "COMADMIN_E_PARTITION_ACCESSDENIED";  // COMADMIN_E_PARTITION_ACCESSDENIED
            case -0x7feef7e7:
              return "COMADMIN_E_PARTITION_MSI_ONLY";  // COMADMIN_E_PARTITION_MSI_ONLY
            case -0x7feef7e6:
              return "COMADMIN_E_LEGACYCOMPS_NOT_ALLOWED_IN_1_0_FORMAT";  // COMADMIN_E_LEGACYCOMPS_NOT_ALLOWED_IN_1_0_FORMAT
            case -0x7feef7e5:
              return "COMADMIN_E_LEGACYCOMPS_NOT_ALLOWED_IN_NONBASE_PARTITIONS";  // COMADMIN_E_LEGACYCOMPS_NOT_ALLOWED_IN_NONBASE_PARTITIONS
            case -0x7feef7e4:
              return "COMADMIN_E_COMP_MOVE_SOURCE";  // COMADMIN_E_COMP_MOVE_SOURCE
            case -0x7feef7e3:
              return "COMADMIN_E_COMP_MOVE_DEST";  // COMADMIN_E_COMP_MOVE_DEST
            }
          }
        }
        else if (error_code < -0x7feafe8f) {
          if (error_code == -0x7feafe90) {
            return "DVERR_INVALIDTARGET";  // DVERR_INVALIDTARGET
          }
          if (error_code < -0x7feaff6e) {
            if (error_code == -0x7feaff6f) {
              return "DVERR_INVALIDGROUP";  // DVERR_INVALIDGROUP
            }
            if (error_code < -0x7feaffe1) {
              if (error_code == -0x7feaffe2) {
                return "DVERR_BUFFERTOOSMALL";  // DVERR_BUFFERTOOSMALL
              }
              if (error_code == -0x7feef7e1) {
                return "COMADMIN_E_BASEPARTITION_REQUIRED_IN_SET";  // COMADMIN_E_BASEPARTITION_REQUIRED_IN_SET
              }
              if (error_code == -0x7feef7e0) {
                return "COMADMIN_E_CANNOT_ALIAS_EVENTCLASS";  // COMADMIN_E_CANNOT_ALIAS_EVENTCLASS
              }
              if (error_code == -0x7feef7df) {
                return "COMADMIN_E_PRIVATE_ACCESSDENIED";  // COMADMIN_E_PRIVATE_ACCESSDENIED
              }
              if (error_code == -0x7feef7de) {
                return "COMADMIN_E_SAFERINVALID";  // COMADMIN_E_SAFERINVALID
              }
              if (error_code == -0x7feef7dd) {
                return "COMADMIN_E_REGISTRY_ACCESSDENIED";  // COMADMIN_E_REGISTRY_ACCESSDENIED
              }
            }
            else {
              if (error_code == -0x7feaffb6) {
                return "DVERR_EXCEPTION";  // DVERR_EXCEPTION
              }
              if (error_code == -0x7feaff88) {
                return "DVERR_INVALIDFLAGS";  // DVERR_INVALIDFLAGS
              }
              if (error_code == -0x7feaff7e) {
                return "DVERR_INVALIDOBJECT";  // DVERR_INVALIDOBJECT
              }
              if (error_code == -0x7feaff79) {
                return "DVERR_INVALIDPLAYER";  // DVERR_INVALIDPLAYER
              }
            }
          }
          else {
            if (error_code == -0x7feaff6a) {
              return "DVERR_INVALIDHANDLE";  // DVERR_INVALIDHANDLE
            }
            if (error_code == -0x7feafed4) {
              return "DVERR_SESSIONLOST";  // DVERR_SESSIONLOST
            }
            if (error_code == -0x7feafed2) {
              return "DVERR_NOVOICESESSION";  // DVERR_NOVOICESESSION
            }
            if (error_code == -0x7feafe98) {
              return "DVERR_CONNECTIONLOST";  // DVERR_CONNECTIONLOST
            }
            if (error_code == -0x7feafe97) {
              return "DVERR_NOTINITIALIZED";  // DVERR_NOTINITIALIZED
            }
            if (error_code == -0x7feafe96) {
              return "DVERR_CONNECTED";  // DVERR_CONNECTED
            }
            if (error_code == -0x7feafe95) {
              return "DVERR_NOTCONNECTED";  // DVERR_NOTCONNECTED
            }
            if (error_code == -0x7feafe92) {
              return "DVERR_CONNECTABORTING";  // DVERR_CONNECTABORTING
            }
            if (error_code == -0x7feafe91) {
              return "DVERR_NOTALLOWED";  // DVERR_NOTALLOWED
            }
          }
        }
        else {
          switch(error_code) {
          case -0x7feafe8f:
            return "DVERR_TRANSPORTNOTHOST";  // DVERR_TRANSPORTNOTHOST
          case -0x7feafe8e:
            return "DVERR_COMPRESSIONNOTSUPPORTED";  // DVERR_COMPRESSIONNOTSUPPORTED
          case -0x7feafe8d:
            return "DVERR_ALREADYPENDING";  // DVERR_ALREADYPENDING
          case -0x7feafe8c:
            return "DVERR_SOUNDINITFAILURE";  // DVERR_SOUNDINITFAILURE
          case -0x7feafe8b:
            return "DVERR_TIMEOUT";  // DVERR_TIMEOUT
          case -0x7feafe8a:
            return "DVERR_CONNECTABORTED";  // DVERR_CONNECTABORTED
          case -0x7feafe89:
            return "DVERR_NO3DSOUND";  // DVERR_NO3DSOUND
          case -0x7feafe88:
            return "DVERR_ALREADYBUFFERED";  // DVERR_ALREADYBUFFERED
          case -0x7feafe87:
            return "DVERR_NOTBUFFERED";  // DVERR_NOTBUFFERED
          case -0x7feafe86:
            return "DVERR_HOSTING";  // DVERR_HOSTING
          case -0x7feafe85:
            return "DVERR_NOTHOSTING";  // DVERR_NOTHOSTING
          case -0x7feafe84:
            return "DVERR_INVALIDDEVICE";  // DVERR_INVALIDDEVICE
          case -0x7feafe83:
            return "DVERR_RECORDSYSTEMERROR";  // DVERR_RECORDSYSTEMERROR
          case -0x7feafe82:
            return "DVERR_PLAYBACKSYSTEMERROR";  // DVERR_PLAYBACKSYSTEMERROR
          case -0x7feafe81:
            return "DVERR_SENDERROR";  // DVERR_SENDERROR
          case -0x7feafe80:
            return "DVERR_USERCANCEL";  // DVERR_USERCANCEL
          case -0x7feafe7d:
            return "DVERR_RUNSETUP";  // DVERR_RUNSETUP
          case -0x7feafe7c:
            return "DVERR_INCOMPATIBLEVERSION";  // DVERR_INCOMPATIBLEVERSION
          case -0x7feafe79:
            return "DVERR_INITIALIZED";  // DVERR_INITIALIZED
          case -0x7feafe78:
            return "DVERR_NOTRANSPORT";  // DVERR_NOTRANSPORT
          }
        }
      }
      else if (error_code < -0x7789fda6) {
        if (error_code == -0x7789fda7) {
          return "DDERR_NOTLOADED";  // DDERR_NOTLOADED
        }
        if (error_code < -0x7789ff69) {
          if (error_code == -0x7789ff6a) {
            return "DDERR_INVALIDRECT";  // DDERR_INVALIDRECT
          }
          if (error_code < -0x7fea7c9f) {
            if (error_code == -0x7fea7ca0) {
              return "DPNERR_INVALIDHANDLE";  // DPNERR_INVALIDHANDLE
            }
            if (error_code < -0x7fea7e8f) {
              if (error_code == -0x7fea7e90) {
                return "DPNERR_CONVERSION";  // DPNERR_CONVERSION
              }
              if (error_code < -0x7fea7f9f) {
                if (error_code == -0x7fea7fa0) {
                  return "DPNERR_ALREADYCONNECTED";  // DPNERR_ALREADYCONNECTED
                }
                if (error_code < -0x7feafe70) {
                  if (error_code == -0x7feafe71) {
                    return "DVERR_INVALIDBUFFER";  // DVERR_INVALIDBUFFER
                  }
                  if (error_code == -0x7feafe76) {
                    return "DVERR_TRANSPORTNOTINIT";  // DVERR_TRANSPORTNOTINIT
                  }
                  if (error_code == -0x7feafe75) {
                    return "DVERR_TRANSPORTNOSESSION";  // DVERR_TRANSPORTNOSESSION
                  }
                  if (error_code == -0x7feafe74) {
                    return "DVERR_TRANSPORTNOPLAYER";  // DVERR_TRANSPORTNOPLAYER
                  }
                  if (error_code == -0x7feafe73) {
                    return "DVERR_USERBACK";  // DVERR_USERBACK
                  }
                  if (error_code == -0x7feafe72) {
                    return "DVERR_NORECVOLAVAILABLE";  // DVERR_NORECVOLAVAILABLE
                  }
                }
                else {
                  if (error_code == -0x7feafe70) {
                    return "DVERR_LOCKEDBUFFER";  // DVERR_LOCKEDBUFFER
                  }
                  if (error_code == -0x7fea7fd0) {
                    return "DPNERR_ABORTED";  // DPNERR_ABORTED
                  }
                  if (error_code == -0x7fea7fc0) {
                    return "DPNERR_ADDRESSING";  // DPNERR_ADDRESSING
                  }
                  if (error_code == -0x7fea7fb0) {
                    return "DPNERR_ALREADYCLOSING";  // DPNERR_ALREADYCLOSING
                  }
                }
              }
              else if (error_code < -0x7fea7edf) {
                if (error_code == -0x7fea7ee0) {
                  return "DPNERR_CANTCREATEGROUP";  // DPNERR_CANTCREATEGROUP
                }
                if (error_code == -0x7fea7f90) {
                  return "DPNERR_ALREADYDISCONNECTING";  // DPNERR_ALREADYDISCONNECTING
                }
                if (error_code == -0x7fea7f80) {
                  return "DPNERR_ALREADYINITIALIZED";  // DPNERR_ALREADYINITIALIZED
                }
                if (error_code == -0x7fea7f70) {
                  return "DPNERR_ALREADYREGISTERED";  // DPNERR_ALREADYREGISTERED
                }
                if (error_code == -0x7fea7f00) {
                  return "DPNERR_BUFFERTOOSMALL";  // DPNERR_BUFFERTOOSMALL
                }
                if (error_code == -0x7fea7ef0) {
                  return "DPNERR_CANNOTCANCEL";  // DPNERR_CANNOTCANCEL
                }
              }
              else {
                if (error_code == -0x7fea7ed0) {
                  return "DPNERR_CANTCREATEPLAYER";  // DPNERR_CANTCREATEPLAYER
                }
                if (error_code == -0x7fea7ec0) {
                  return "DPNERR_CANTLAUNCHAPPLICATION";  // DPNERR_CANTLAUNCHAPPLICATION
                }
                if (error_code == -0x7fea7eb0) {
                  return "DPNERR_CONNECTING";  // DPNERR_CONNECTING
                }
                if (error_code == -0x7fea7ea0) {
                  return "DPNERR_CONNECTIONLOST";  // DPNERR_CONNECTIONLOST
                }
              }
            }
            else if (error_code < -0x7fea7d9f) {
              if (error_code == -0x7fea7da0) {
                return "DPNERR_HOSTREJECTEDCONNECTION";  // DPNERR_HOSTREJECTEDCONNECTION
              }
              if (error_code < -0x7fea7def) {
                if (error_code == -0x7fea7df0) {
                  return "DPNERR_ENUMQUERYTOOLARGE";  // DPNERR_ENUMQUERYTOOLARGE
                }
                if (error_code == -0x7fea7e8b) {
                  return "DPNERR_DATATOOLARGE";  // DPNERR_DATATOOLARGE
                }
                if (error_code == -0x7fea7e80) {
                  return "DPNERR_DOESNOTEXIST";  // DPNERR_DOESNOTEXIST
                }
                if (error_code == -0x7fea7e7b) {
                  return "DPNERR_DPNSVRNOTAVAILABLE";  // DPNERR_DPNSVRNOTAVAILABLE
                }
                if (error_code == -0x7fea7e70) {
                  return "DPNERR_DUPLICATECOMMAND";  // DPNERR_DUPLICATECOMMAND
                }
                if (error_code == -0x7fea7e00) {
                  return "DPNERR_ENDPOINTNOTRECEIVING";  // DPNERR_ENDPOINTNOTRECEIVING
                }
              }
              else {
                if (error_code == -0x7fea7de0) {
                  return "DPNERR_ENUMRESPONSETOOLARGE";  // DPNERR_ENUMRESPONSETOOLARGE
                }
                if (error_code == -0x7fea7dd0) {
                  return "DPNERR_EXCEPTION";  // DPNERR_EXCEPTION
                }
                if (error_code == -0x7fea7dc0) {
                  return "DPNERR_GROUPNOTEMPTY";  // DPNERR_GROUPNOTEMPTY
                }
                if (error_code == -0x7fea7db0) {
                  return "DPNERR_HOSTING";  // DPNERR_HOSTING
                }
              }
            }
            else {
              if (error_code == -0x7fea7d90) {
                return "DPNERR_HOSTTERMINATEDSESSION";  // DPNERR_HOSTTERMINATEDSESSION
              }
              if (error_code == -0x7fea7d80) {
                return "DPNERR_INCOMPLETEADDRESS";  // DPNERR_INCOMPLETEADDRESS
              }
              if (error_code == -0x7fea7d70) {
                return "DPNERR_INVALIDADDRESSFORMAT";  // DPNERR_INVALIDADDRESSFORMAT
              }
              if (error_code == -0x7fea7d00) {
                return "DPNERR_INVALIDAPPLICATION";  // DPNERR_INVALIDAPPLICATION
              }
              if (error_code == -0x7fea7cf0) {
                return "DPNERR_INVALIDCOMMAND";  // DPNERR_INVALIDCOMMAND
              }
              if (error_code == -0x7fea7ce0) {
                return "DPNERR_INVALIDDEVICEADDRESS";  // DPNERR_INVALIDDEVICEADDRESS
              }
              if (error_code == -0x7fea7cd0) {
                return "DPNERR_INVALIDENDPOINT";  // DPNERR_INVALIDENDPOINT
              }
              if (error_code == -0x7fea7cc0) {
                return "DPNERR_INVALIDFLAGS";  // DPNERR_INVALIDFLAGS
              }
              if (error_code == -0x7fea7cb0) {
                return "DPNERR_INVALIDGROUP";  // DPNERR_INVALIDGROUP
              }
            }
          }
          else if (error_code < -0x7fea7a8f) {
            if (error_code == -0x7fea7a90) {
              return "DPNERR_PLAYERLOST";  // DPNERR_PLAYERLOST
            }
            if (error_code < -0x7fea7b8f) {
              if (error_code == -0x7fea7b90) {
                return "DPNERR_NOCAPS";  // DPNERR_NOCAPS
              }
              if (error_code < -0x7fea7bdf) {
                if (error_code == -0x7fea7be0) {
                  return "DPNERR_INVALIDPLAYER";  // DPNERR_INVALIDPLAYER
                }
                if (error_code == -0x7fea7c90) {
                  return "DPNERR_INVALIDHOSTADDRESS";  // DPNERR_INVALIDHOSTADDRESS
                }
                if (error_code == -0x7fea7c80) {
                  return "DPNERR_INVALIDINSTANCE";  // DPNERR_INVALIDINSTANCE
                }
                if (error_code == -0x7fea7c70) {
                  return "DPNERR_INVALIDINTERFACE";  // DPNERR_INVALIDINTERFACE
                }
                if (error_code == -0x7fea7c00) {
                  return "DPNERR_INVALIDOBJECT";  // DPNERR_INVALIDOBJECT
                }
                if (error_code == -0x7fea7bf0) {
                  return "DPNERR_INVALIDPASSWORD";  // DPNERR_INVALIDPASSWORD
                }
              }
              else {
                if (error_code == -0x7fea7bd0) {
                  return "DPNERR_INVALIDPRIORITY";  // DPNERR_INVALIDPRIORITY
                }
                if (error_code == -0x7fea7bc0) {
                  return "DPNERR_INVALIDSTRING";  // DPNERR_INVALIDSTRING
                }
                if (error_code == -0x7fea7bb0) {
                  return "DPNERR_INVALIDURL";  // DPNERR_INVALIDURL
                }
                if (error_code == -0x7fea7ba0) {
                  return "DPNERR_INVALIDVERSION";  // DPNERR_INVALIDVERSION
                }
              }
            }
            else {
              if (error_code == -0x7fea7b80) {
                return "DPNERR_NOCONNECTION";  // DPNERR_NOCONNECTION
              }
              if (error_code == -0x7fea7b70) {
                return "DPNERR_NOHOSTPLAYER";  // DPNERR_NOHOSTPLAYER
              }
              if (error_code == -0x7fea7b00) {
                return "DPNERR_NOMOREADDRESSCOMPONENTS";  // DPNERR_NOMOREADDRESSCOMPONENTS
              }
              if (error_code == -0x7fea7af0) {
                return "DPNERR_NORESPONSE";  // DPNERR_NORESPONSE
              }
              if (error_code == -0x7fea7ae0) {
                return "DPNERR_NOTALLOWED";  // DPNERR_NOTALLOWED
              }
              if (error_code == -0x7fea7ad0) {
                return "DPNERR_NOTHOST";  // DPNERR_NOTHOST
              }
              if (error_code == -0x7fea7ac0) {
                return "DPNERR_NOTREADY";  // DPNERR_NOTREADY
              }
              if (error_code == -0x7fea7ab0) {
                return "DPNERR_NOTREGISTERED";  // DPNERR_NOTREGISTERED
              }
              if (error_code == -0x7fea7aa0) {
                return "DPNERR_PLAYERALREADYINGROUP";  // DPNERR_PLAYERALREADYINGROUP
              }
            }
          }
          else if (error_code < -0x7789ffeb) {
            if (error_code == -0x7789ffec) {
              return "DDERR_CANNOTDETACHSURFACE";  // DDERR_CANNOTDETACHSURFACE
            }
            if (error_code < -0x7fea79cf) {
              if (error_code == -0x7fea79d0) {
                return "DPNERR_TIMEDOUT";  // DPNERR_TIMEDOUT
              }
              if (error_code == -0x7fea7a80) {
                return "DPNERR_PLAYERNOTINGROUP";  // DPNERR_PLAYERNOTINGROUP
              }
              if (error_code == -0x7fea7a70) {
                return "DPNERR_PLAYERNOTREACHABLE";  // DPNERR_PLAYERNOTREACHABLE
              }
              if (error_code == -0x7fea7a00) {
                return "DPNERR_SENDTOOLARGE";  // DPNERR_SENDTOOLARGE
              }
              if (error_code == -0x7fea79f0) {
                return "DPNERR_SESSIONFULL";  // DPNERR_SESSIONFULL
              }
              if (error_code == -0x7fea79e0) {
                return "DPNERR_TABLEFULL";  // DPNERR_TABLEFULL
              }
            }
            else {
              if (error_code == -0x7fea79c0) {
                return "DPNERR_UNINITIALIZED";  // DPNERR_UNINITIALIZED
              }
              if (error_code == -0x7fea79b0) {
                return "DPNERR_USERCANCEL";  // DPNERR_USERCANCEL
              }
              if (error_code == -0x7789fffb) {
                return "DDERR_ALREADYINITIALIZED";  // DDERR_ALREADYINITIALIZED
              }
              if (error_code == -0x7789fff6) {
                return "DDERR_CANNOTATTACHSURFACE";  // DDERR_CANNOTATTACHSURFACE
              }
            }
          }
          else {
            if (error_code == -0x7789ffd8) {
              return "DDERR_CURRENTLYNOTAVAIL";  // DDERR_CURRENTLYNOTAVAIL
            }
            if (error_code == -0x7789ffc9) {
              return "DDERR_EXCEPTION";  // DDERR_EXCEPTION
            }
            if (error_code == -0x7789ffa6) {
              return "DDERR_HEIGHTALIGN";  // DDERR_HEIGHTALIGN
            }
            if (error_code == -0x7789ffa1) {
              return "DDERR_INCOMPATIBLEPRIMARY";  // DDERR_INCOMPATIBLEPRIMARY
            }
            if (error_code == -0x7789ff9c) {
              return "DDERR_INVALIDCAPS";  // DDERR_INVALIDCAPS
            }
            if (error_code == -0x7789ff92) {
              return "DDERR_INVALIDCLIPLIST";  // DDERR_INVALIDCLIPLIST
            }
            if (error_code == -0x7789ff88) {
              return "DDERR_INVALIDMODE";  // DDERR_INVALIDMODE
            }
            if (error_code == -0x7789ff7e) {
              return "DDERR_INVALIDOBJECT";  // DDERR_INVALIDOBJECT
            }
            if (error_code == -0x7789ff6f) {
              return "DDERR_INVALIDPIXELFORMAT";  // DDERR_INVALIDPIXELFORMAT
            }
          }
        }
        else if (error_code < -0x7789fe1f) {
          if (error_code == -0x7789fe20) {
            return "DDERR_TOOBIGSIZE";  // DDERR_TOOBIGSIZE
          }
          if (error_code < -0x7789fec3) {
            if (error_code == -0x7789fec4) {
              return "DDERR_NOT4BITCOLOR";  // DDERR_NOT4BITCOLOR
            }
            if (error_code < -0x7789ff21) {
              if (error_code == -0x7789ff22) {
                return "DDERR_NODIRECTDRAWSUPPORT";  // DDERR_NODIRECTDRAWSUPPORT
              }
              if (error_code < -0x7789ff32) {
                if (error_code == -0x7789ff33) {
                  return "DDERR_NOCLIPLIST";  // DDERR_NOCLIPLIST
                }
                if (error_code == -0x7789ff60) {
                  return "DDERR_LOCKEDSURFACES";  // DDERR_LOCKEDSURFACES
                }
                if (error_code == -0x7789ff56) {
                  return "DDERR_NO3D";  // DDERR_NO3D
                }
                if (error_code == -0x7789ff4c) {
                  return "DDERR_NOALPHAHW";  // DDERR_NOALPHAHW
                }
                if (error_code == -0x7789ff4b) {
                  return "DDERR_NOSTEREOHARDWARE";  // DDERR_NOSTEREOHARDWARE
                }
                if (error_code == -0x7789ff4a) {
                  return "DDERR_NOSURFACELEFT";  // DDERR_NOSURFACELEFT
                }
              }
              else {
                if (error_code == -0x7789ff2e) {
                  return "DDERR_NOCOLORCONVHW";  // DDERR_NOCOLORCONVHW
                }
                if (error_code == -0x7789ff2c) {
                  return "DDERR_NOCOOPERATIVELEVELSET";  // DDERR_NOCOOPERATIVELEVELSET
                }
                if (error_code == -0x7789ff29) {
                  return "DDERR_NOCOLORKEY";  // DDERR_NOCOLORKEY
                }
                if (error_code == -0x7789ff24) {
                  return "DDERR_NOCOLORKEYHW";  // DDERR_NOCOLORKEYHW
                }
              }
            }
            else if (error_code < -0x7789fefb) {
              if (error_code == -0x7789fefc) {
                return "DDERR_NOOVERLAYHW";  // DDERR_NOOVERLAYHW
              }
              if (error_code == -0x7789ff1f) {
                return "DDERR_NOEXCLUSIVEMODE";  // DDERR_NOEXCLUSIVEMODE
              }
              if (error_code == -0x7789ff1a) {
                return "DDERR_NOFLIPHW";  // DDERR_NOFLIPHW
              }
              if (error_code == -0x7789ff10) {
                return "DDERR_NOGDI";  // DDERR_NOGDI
              }
              if (error_code == -0x7789ff06) {
                return "DDERR_NOMIRRORHW";  // DDERR_NOMIRRORHW
              }
              if (error_code == -0x7789ff01) {
                return "DDERR_NOTFOUND";  // DDERR_NOTFOUND
              }
            }
            else {
              if (error_code == -0x7789fef2) {
                return "DDERR_OVERLAPPINGRECTS";  // DDERR_OVERLAPPINGRECTS
              }
              if (error_code == -0x7789fee8) {
                return "DDERR_NORASTEROPHW";  // DDERR_NORASTEROPHW
              }
              if (error_code == -0x7789fede) {
                return "DDERR_NOROTATIONHW";  // DDERR_NOROTATIONHW
              }
              if (error_code == -0x7789feca) {
                return "DDERR_NOSTRETCHHW";  // DDERR_NOSTRETCHHW
              }
            }
          }
          else if (error_code < -0x7789fe7c) {
            if (error_code == -0x7789fe7d) {
              return "DDERR_PALETTEBUSY";  // DDERR_PALETTEBUSY
            }
            if (error_code < -0x7789fea1) {
              if (error_code == -0x7789fea2) {
                return "DDERR_NOZOVERLAYHW";  // DDERR_NOZOVERLAYHW
              }
              if (error_code == -0x7789fec3) {
                return "DDERR_NOT4BITCOLORINDEX";  // DDERR_NOT4BITCOLORINDEX
              }
              if (error_code == -0x7789fec0) {
                return "DDERR_NOT8BITCOLOR";  // DDERR_NOT8BITCOLOR
              }
              if (error_code == -0x7789feb6) {
                return "DDERR_NOTEXTUREHW";  // DDERR_NOTEXTUREHW
              }
              if (error_code == -0x7789feb1) {
                return "DDERR_NOVSYNCHW";  // DDERR_NOVSYNCHW
              }
              if (error_code == -0x7789feac) {
                return "DDERR_NOZBUFFERHW";  // DDERR_NOZBUFFERHW
              }
            }
            else {
              if (error_code == -0x7789fe98) {
                return "DDERR_OUTOFCAPS";  // DDERR_OUTOFCAPS
              }
              if (error_code == -0x7789fe84) {
                return "D3DERR_OUTOFVIDEOMEMORY";  // D3DERR_OUTOFVIDEOMEMORY
              }
              if (error_code == -0x7789fe82) {
                return "DDERR_OVERLAYCANTCLIP";  // DDERR_OVERLAYCANTCLIP
              }
              if (error_code == -0x7789fe80) {
                return "DDERR_OVERLAYCOLORKEYONLYONEACTIVE";  // DDERR_OVERLAYCOLORKEYONLYONEACTIVE
              }
            }
          }
          else {
            if (error_code == -0x7789fe70) {
              return "DDERR_COLORKEYNOTSET";  // DDERR_COLORKEYNOTSET
            }
            if (error_code == -0x7789fe66) {
              return "DDERR_SURFACEALREADYATTACHED";  // DDERR_SURFACEALREADYATTACHED
            }
            if (error_code == -0x7789fe5c) {
              return "DDERR_SURFACEALREADYDEPENDENT";  // DDERR_SURFACEALREADYDEPENDENT
            }
            if (error_code == -0x7789fe52) {
              return "DDERR_SURFACEBUSY";  // DDERR_SURFACEBUSY
            }
            if (error_code == -0x7789fe4d) {
              return "DDERR_CANTLOCKSURFACE";  // DDERR_CANTLOCKSURFACE
            }
            if (error_code == -0x7789fe48) {
              return "DDERR_SURFACEISOBSCURED";  // DDERR_SURFACEISOBSCURED
            }
            if (error_code == -0x7789fe3e) {
              return "DDERR_SURFACELOST";  // DDERR_SURFACELOST
            }
            if (error_code == -0x7789fe34) {
              return "DDERR_SURFACENOTATTACHED";  // DDERR_SURFACENOTATTACHED
            }
            if (error_code == -0x7789fe2a) {
              return "DDERR_TOOBIGHEIGHT";  // DDERR_TOOBIGHEIGHT
            }
          }
        }
        else {
          switch(error_code) {
          case -0x7789fe16:
            return "DDERR_TOOBIGWIDTH";  // DDERR_TOOBIGWIDTH
          case -0x7789fe02:
            return "DDERR_UNSUPPORTEDFORMAT";  // DDERR_UNSUPPORTEDFORMAT
          case -0x7789fdf8:
            return "DDERR_UNSUPPORTEDMASK";  // DDERR_UNSUPPORTEDMASK
          case -0x7789fdf7:
            return "DDERR_INVALIDSTREAM";  // DDERR_INVALIDSTREAM
          case -0x7789fde7:
            return "DDERR_VERTICALBLANKINPROGRESS";  // DDERR_VERTICALBLANKINPROGRESS
          case -0x7789fde4:
            return "DDERR_WASSTILLDRAWING";  // DDERR_WASSTILLDRAWING
          case -0x7789fde2:
            return "DDERR_DDSCAPSCOMPLEXREQUIRED";  // DDERR_DDSCAPSCOMPLEXREQUIRED
          case -0x7789fdd0:
            return "DDERR_XALIGN";  // DDERR_XALIGN
          case -0x7789fdcf:
            return "DDERR_INVALIDDIRECTDRAWGUID";  // DDERR_INVALIDDIRECTDRAWGUID
          case -0x7789fdce:
            return "DDERR_DIRECTDRAWALREADYCREATED";  // DDERR_DIRECTDRAWALREADYCREATED
          case -0x7789fdcd:
            return "DDERR_NODIRECTDRAWHW";  // DDERR_NODIRECTDRAWHW
          case -0x7789fdcc:
            return "DDERR_PRIMARYSURFACEALREADYEXISTS";  // DDERR_PRIMARYSURFACEALREADYEXISTS
          case -0x7789fdcb:
            return "DDERR_NOEMULATION";  // DDERR_NOEMULATION
          case -0x7789fdca:
            return "DDERR_REGIONTOOSMALL";  // DDERR_REGIONTOOSMALL
          case -0x7789fdc9:
            return "DDERR_CLIPPERISUSINGHWND";  // DDERR_CLIPPERISUSINGHWND
          case -0x7789fdc8:
            return "DDERR_NOCLIPPERATTACHED";  // DDERR_NOCLIPPERATTACHED
          case -0x7789fdc7:
            return "DDERR_NOHWND";  // DDERR_NOHWND
          case -0x7789fdc6:
            return "DDERR_HWNDSUBCLASSED";  // DDERR_HWNDSUBCLASSED
          case -0x7789fdc5:
            return "DDERR_HWNDALREADYSET";  // DDERR_HWNDALREADYSET
          case -0x7789fdc4:
            return "DDERR_NOPALETTEATTACHED";  // DDERR_NOPALETTEATTACHED
          case -0x7789fdc3:
            return "DDERR_NOPALETTEHW";  // DDERR_NOPALETTEHW
          case -0x7789fdc2:
            return "DDERR_BLTFASTCANTCLIP";  // DDERR_BLTFASTCANTCLIP
          case -0x7789fdc1:
            return "DDERR_NOBLTHW";  // DDERR_NOBLTHW
          case -0x7789fdc0:
            return "DDERR_NODDROPSHW";  // DDERR_NODDROPSHW
          case -0x7789fdbf:
            return "DDERR_OVERLAYNOTVISIBLE";  // DDERR_OVERLAYNOTVISIBLE
          case -0x7789fdbe:
            return "DDERR_NOOVERLAYDEST";  // DDERR_NOOVERLAYDEST
          case -0x7789fdbd:
            return "DDERR_INVALIDPOSITION";  // DDERR_INVALIDPOSITION
          case -0x7789fdbc:
            return "DDERR_NOTAOVERLAYSURFACE";  // DDERR_NOTAOVERLAYSURFACE
          case -0x7789fdbb:
            return "DDERR_EXCLUSIVEMODEALREADYSET";  // DDERR_EXCLUSIVEMODEALREADYSET
          case -0x7789fdba:
            return "DDERR_NOTFLIPPABLE";  // DDERR_NOTFLIPPABLE
          case -0x7789fdb9:
            return "DDERR_CANTDUPLICATE";  // DDERR_CANTDUPLICATE
          case -0x7789fdb8:
            return "DDERR_NOTLOCKED";  // DDERR_NOTLOCKED
          case -0x7789fdb7:
            return "DDERR_CANTCREATEDC";  // DDERR_CANTCREATEDC
          case -0x7789fdb6:
            return "DDERR_NODC";  // DDERR_NODC
          case -0x7789fdb5:
            return "DDERR_WRONGMODE";  // DDERR_WRONGMODE
          case -0x7789fdb4:
            return "DDERR_IMPLICITLYCREATED";  // DDERR_IMPLICITLYCREATED
          case -0x7789fdb3:
            return "DDERR_NOTPALETTIZED";  // DDERR_NOTPALETTIZED
          case -0x7789fdb2:
            return "DDERR_UNSUPPORTEDMODE";  // DDERR_UNSUPPORTEDMODE
          case -0x7789fdb1:
            return "DDERR_NOMIPMAPHW";  // DDERR_NOMIPMAPHW
          case -0x7789fdb0:
            return "DDERR_INVALIDSURFACETYPE";  // DDERR_INVALIDSURFACETYPE
          case -0x7789fda8:
            return "DDERR_NOOPTIMIZEHW";  // DDERR_NOOPTIMIZEHW
          }
        }
      }
      else if (error_code < -0x7789f4a8) {
        if (error_code == -0x7789f4a9) {
          return "D3DXERR_SKINNINGNOTSUPPORTED";  // D3DXERR_SKINNINGNOTSUPPORTED
        }
        if (error_code < -0x7789fc93) {
          if (error_code == -0x7789fc94) {
            return "DXFILEERR_NOINTERNET";  // DXFILEERR_NOINTERNET
          }
          if (error_code < -0x7789fca8) {
            if (error_code == -0x7789fca9) {
              return "DXFILEERR_NOTFOUND";  // DXFILEERR_NOTFOUND
            }
            if (error_code < -0x7789fd4a) {
              if (error_code == -0x7789fd4b) {
                return "DDERR_NEWMODE";  // DDERR_NEWMODE
              }
              if (error_code < -0x7789fd6b) {
                if (error_code == -0x7789fd6c) {
                  return "DDERR_CANTPAGEUNLOCK";  // DDERR_CANTPAGEUNLOCK
                }
                if (error_code == -0x7789fda6) {
                  return "DDERR_NOFOCUSWINDOW";  // DDERR_NOFOCUSWINDOW
                }
                if (error_code == -0x7789fda5) {
                  return "DDERR_NOTONMIPMAPSUBLEVEL";  // DDERR_NOTONMIPMAPSUBLEVEL
                }
                if (error_code == -0x7789fd94) {
                  return "DDERR_DCALREADYCREATED";  // DDERR_DCALREADYCREATED
                }
                if (error_code == -0x7789fd8a) {
                  return "DDERR_NONONLOCALVIDMEM";  // DDERR_NONONLOCALVIDMEM
                }
                if (error_code == -0x7789fd80) {
                  return "DDERR_CANTPAGELOCK";  // DDERR_CANTPAGELOCK
                }
              }
              else {
                if (error_code == -0x7789fd58) {
                  return "DDERR_NOTPAGELOCKED";  // DDERR_NOTPAGELOCKED
                }
                if (error_code == -0x7789fd4e) {
                  return "DDERR_MOREDATA";  // DDERR_MOREDATA
                }
                if (error_code == -0x7789fd4d) {
                  return "DDERR_EXPIRED";  // DDERR_EXPIRED
                }
                if (error_code == -0x7789fd4c) {
                  return "DDERR_TESTFINISHED";  // DDERR_TESTFINISHED
                }
              }
            }
            else if (error_code < -0x7789fcad) {
              if (error_code == -0x7789fcae) {
                return "DXFILEERR_BADOBJECT";  // DXFILEERR_BADOBJECT
              }
              if (error_code == -0x7789fd4a) {
                return "DDERR_D3DNOTINITIALIZED";  // DDERR_D3DNOTINITIALIZED
              }
              if (error_code == -0x7789fd49) {
                return "DDERR_VIDEONOTACTIVE";  // DDERR_VIDEONOTACTIVE
              }
              if (error_code == -0x7789fd48) {
                return "DDERR_NOMONITORINFORMATION";  // DDERR_NOMONITORINFORMATION
              }
              if (error_code == -0x7789fd47) {
                return "DDERR_NODRIVERSUPPORT";  // DDERR_NODRIVERSUPPORT
              }
              if (error_code == -0x7789fd45) {
                return "DDERR_DEVICEDOESNTOWNSURFACE";  // DDERR_DEVICEDOESNTOWNSURFACE
              }
            }
            else {
              if (error_code == -0x7789fcad) {
                return "DXFILEERR_BADVALUE";  // DXFILEERR_BADVALUE
              }
              if (error_code == -0x7789fcac) {
                return "DXFILEERR_BADTYPE";  // DXFILEERR_BADTYPE
              }
              if (error_code == -0x7789fcab) {
                return "DXFILEERR_BADSTREAMHANDLE";  // DXFILEERR_BADSTREAMHANDLE
              }
              if (error_code == -0x7789fcaa) {
                return "DXFILEERR_BADALLOC";  // DXFILEERR_BADALLOC
              }
            }
          }
          else {
            switch(error_code) {
            case -0x7789fca8:
              return "DXFILEERR_NOTDONEYET";  // DXFILEERR_NOTDONEYET
            case -0x7789fca7:
              return "DXFILEERR_FILENOTFOUND";  // DXFILEERR_FILENOTFOUND
            case -0x7789fca6:
              return "DXFILEERR_RESOURCENOTFOUND";  // DXFILEERR_RESOURCENOTFOUND
            case -0x7789fca5:
              return "DXFILEERR_URLNOTFOUND";  // DXFILEERR_URLNOTFOUND
            case -0x7789fca4:
              return "DXFILEERR_BADRESOURCE";  // DXFILEERR_BADRESOURCE
            case -0x7789fca3:
              return "DXFILEERR_BADFILETYPE";  // DXFILEERR_BADFILETYPE
            case -0x7789fca2:
              return "DXFILEERR_BADFILEVERSION";  // DXFILEERR_BADFILEVERSION
            case -0x7789fca1:
              return "DXFILEERR_BADFILEFLOATSIZE";  // DXFILEERR_BADFILEFLOATSIZE
            case -0x7789fca0:
              return "DXFILEERR_BADFILECOMPRESSIONTYPE";  // DXFILEERR_BADFILECOMPRESSIONTYPE
            case -0x7789fc9f:
              return "DXFILEERR_BADFILE";  // DXFILEERR_BADFILE
            case -0x7789fc9e:
              return "DXFILEERR_PARSEERROR";  // DXFILEERR_PARSEERROR
            case -0x7789fc9d:
              return "DXFILEERR_NOTEMPLATE";  // DXFILEERR_NOTEMPLATE
            case -0x7789fc9c:
              return "DXFILEERR_BADARRAYSIZE";  // DXFILEERR_BADARRAYSIZE
            case -0x7789fc9b:
              return "DXFILEERR_BADDATAREFERENCE";  // DXFILEERR_BADDATAREFERENCE
            case -0x7789fc9a:
              return "DXFILEERR_INTERNALERROR";  // DXFILEERR_INTERNALERROR
            case -0x7789fc99:
              return "DXFILEERR_NOMOREOBJECTS";  // DXFILEERR_NOMOREOBJECTS
            case -0x7789fc98:
              return "DXFILEERR_BADINTRINSICS";  // DXFILEERR_BADINTRINSICS
            case -0x7789fc97:
              return "DXFILEERR_NOMORESTREAMHANDLES";  // DXFILEERR_NOMORESTREAMHANDLES
            case -0x7789fc96:
              return "DXFILEERR_NOMOREDATA";  // DXFILEERR_NOMOREDATA
            case -0x7789fc95:
              return "DXFILEERR_BADCACHEFILE";  // DXFILEERR_BADCACHEFILE
            }
          }
        }
        else if (error_code < -0x7789f7e7) {
          if (error_code == -0x7789f7e8) {
            return "D3DERR_WRONGTEXTUREFORMAT";  // D3DERR_WRONGTEXTUREFORMAT
          }
          switch(error_code) {
          case -0x7789fc7c:
            return "D3DXFERR_BADOBJECT";  // D3DXFERR_BADOBJECT
          case -0x7789fc7b:
            return "D3DXFERR_BADVALUE";  // D3DXFERR_BADVALUE
          case -0x7789fc7a:
            return "D3DXFERR_BADTYPE";  // D3DXFERR_BADTYPE
          case -0x7789fc79:
            return "D3DXFERR_NOTFOUND";  // D3DXFERR_NOTFOUND
          case -0x7789fc78:
            return "D3DXFERR_NOTDONEYET";  // D3DXFERR_NOTDONEYET
          case -0x7789fc77:
            return "D3DXFERR_FILENOTFOUND";  // D3DXFERR_FILENOTFOUND
          case -0x7789fc76:
            return "D3DXFERR_RESOURCENOTFOUND";  // D3DXFERR_RESOURCENOTFOUND
          case -0x7789fc75:
            return "D3DXFERR_BADRESOURCE";  // D3DXFERR_BADRESOURCE
          case -0x7789fc74:
            return "D3DXFERR_BADFILETYPE";  // D3DXFERR_BADFILETYPE
          case -0x7789fc73:
            return "D3DXFERR_BADFILEVERSION";  // D3DXFERR_BADFILEVERSION
          case -0x7789fc72:
            return "D3DXFERR_BADFILEFLOATSIZE";  // D3DXFERR_BADFILEFLOATSIZE
          case -0x7789fc71:
            return "D3DXFERR_BADFILE";  // D3DXFERR_BADFILE
          case -0x7789fc70:
            return "D3DXFERR_PARSEERROR";  // D3DXFERR_PARSEERROR
          case -0x7789fc6f:
            return "D3DXFERR_BADARRAYSIZE";  // D3DXFERR_BADARRAYSIZE
          case -0x7789fc6e:
            return "D3DXFERR_BADDATAREFERENCE";  // D3DXFERR_BADDATAREFERENCE
          case -0x7789fc6d:
            return "D3DXFERR_NOMOREOBJECTS";  // D3DXFERR_NOMOREOBJECTS
          case -0x7789fc6c:
            return "D3DXFERR_NOMOREDATA";  // D3DXFERR_NOMOREDATA
          case -0x7789fc6b:
            return "D3DXFERR_BADCACHEFILE";  // D3DXFERR_BADCACHEFILE
          }
        }
        else if (error_code < -0x7789f799) {
          if (error_code == -0x7789f79a) {
            return "D3DERR_NOTFOUND";  // D3DERR_NOTFOUND
          }
          if (error_code < -0x7789f7e1) {
            if (error_code == -0x7789f7e2) {
              return "D3DERR_CONFLICTINGTEXTUREFILTER";  // D3DERR_CONFLICTINGTEXTUREFILTER
            }
            if (error_code == -0x7789f7e7) {
              return "D3DERR_UNSUPPORTEDCOLOROPERATION";  // D3DERR_UNSUPPORTEDCOLOROPERATION
            }
            if (error_code == -0x7789f7e6) {
              return "D3DERR_UNSUPPORTEDCOLORARG";  // D3DERR_UNSUPPORTEDCOLORARG
            }
            if (error_code == -0x7789f7e5) {
              return "D3DERR_UNSUPPORTEDALPHAOPERATION";  // D3DERR_UNSUPPORTEDALPHAOPERATION
            }
            if (error_code == -0x7789f7e4) {
              return "D3DERR_UNSUPPORTEDALPHAARG";  // D3DERR_UNSUPPORTEDALPHAARG
            }
            if (error_code == -0x7789f7e3) {
              return "D3DERR_TOOMANYOPERATIONS";  // D3DERR_TOOMANYOPERATIONS
            }
          }
          else {
            if (error_code == -0x7789f7e1) {
              return "D3DERR_UNSUPPORTEDFACTORVALUE";  // D3DERR_UNSUPPORTEDFACTORVALUE
            }
            if (error_code == -0x7789f7df) {
              return "D3DERR_CONFLICTINGRENDERSTATE";  // D3DERR_CONFLICTINGRENDERSTATE
            }
            if (error_code == -0x7789f7de) {
              return "D3DERR_UNSUPPORTEDTEXTUREFILTER";  // D3DERR_UNSUPPORTEDTEXTUREFILTER
            }
            if (error_code == -0x7789f7da) {
              return "D3DERR_CONFLICTINGTEXTUREPALETTE";  // D3DERR_CONFLICTINGTEXTUREPALETTE
            }
            if (error_code == -0x7789f7d9) {
              return "D3DERR_DRIVERINTERNALERROR";  // D3DERR_DRIVERINTERNALERROR
            }
          }
        }
        else if (error_code < -0x7789f793) {
          if (error_code == -0x7789f794) {
            return "D3DERR_INVALIDCALL";  // D3DERR_INVALIDCALL
          }
          if (error_code == -0x7789f799) {
            return "D3DERR_MOREDATA";  // D3DERR_MOREDATA
          }
          if (error_code == -0x7789f798) {
            return "D3DERR_DEVICELOST";  // D3DERR_DEVICELOST
          }
          if (error_code == -0x7789f797) {
            return "D3DERR_DEVICENOTRESET";  // D3DERR_DEVICENOTRESET
          }
          if (error_code == -0x7789f796) {
            return "D3DERR_NOTAVAILABLE";  // D3DERR_NOTAVAILABLE
          }
          if (error_code == -0x7789f795) {
            return "D3DERR_INVALIDDEVICE";  // D3DERR_INVALIDDEVICE
          }
        }
        else {
          if (error_code == -0x7789f793) {
            return "D3DERR_DRIVERINVALIDCALL";  // D3DERR_DRIVERINVALIDCALL
          }
          if (error_code == -0x7789f4ac) {
            return "D3DXERR_CANNOTMODIFYINDEXBUFFER";  // D3DXERR_CANNOTMODIFYINDEXBUFFER
          }
          if (error_code == -0x7789f4ab) {
            return "D3DXERR_INVALIDMESH";  // D3DXERR_INVALIDMESH
          }
          if (error_code == -0x7789f4aa) {
            return "D3DXERR_CANNOTATTRSORT";  // D3DXERR_CANNOTATTRSORT
          }
        }
      }
      else if (error_code < -0x7787eed7) {
        if (error_code == -0x7787eed8) {
          return "DMUS_E_BADWAVELINK";  // DMUS_E_BADWAVELINK
        }
        if (error_code < -0x7787eefc) {
          if (error_code == -0x7787eefd) {
            return "DMUS_E_DEVICE_IN_USE";  // DMUS_E_DEVICE_IN_USE
          }
          if (error_code < -0x7787ff87) {
            if (error_code == -0x7787ff88) {
              return "DSERR_NODRIVER";  // DSERR_NODRIVER
            }
            if (error_code < -0x7787fff5) {
              if (error_code == -0x7787fff6) {
                return "DSERR_ALLOCATED";  // DSERR_ALLOCATED
              }
              if (error_code == -0x7789f4a8) {
                return "D3DXERR_TOOMANYINFLUENCES";  // D3DXERR_TOOMANYINFLUENCES
              }
              if (error_code == -0x7789f4a7) {
                return "D3DXERR_INVALIDDATA";  // D3DXERR_INVALIDDATA
              }
              if (error_code == -0x7789f4a6) {
                return "D3DXERR_LOADEDMESHASNODATA";  // D3DXERR_LOADEDMESHASNODATA
              }
              if (error_code == -0x7789f4a5) {
                return "D3DXERR_DUPLICATENAMEDFRAGMENT";  // D3DXERR_DUPLICATENAMEDFRAGMENT
              }
              if (error_code == -0x7789f4a4) {
                return "D3DXERR_CANNOTREMOVELASTITEM";  // D3DXERR_CANNOTREMOVELASTITEM
              }
            }
            else {
              if (error_code == -0x7787ffe2) {
                return "DSERR_CONTROLUNAVAIL";  // DSERR_CONTROLUNAVAIL
              }
              if (error_code == -0x7787ffce) {
                return "DSERR_INVALIDCALL";  // DSERR_INVALIDCALL
              }
              if (error_code == -0x7787ffba) {
                return "DSERR_PRIOLEVELNEEDED";  // DSERR_PRIOLEVELNEEDED
              }
              if (error_code == -0x7787ff9c) {
                return "DSERR_BADFORMAT";  // DSERR_BADFORMAT
              }
            }
          }
          else if (error_code < -0x7787ff41) {
            if (error_code == -0x7787ff42) {
              return "DSERR_DS8_REQUIRED";  // DSERR_DS8_REQUIRED
            }
            if (error_code == -0x7787ff7e) {
              return "DSERR_ALREADYINITIALIZED";  // DSERR_ALREADYINITIALIZED
            }
            if (error_code == -0x7787ff6a) {
              return "DSERR_BUFFERLOST";  // DSERR_BUFFERLOST
            }
            if (error_code == -0x7787ff60) {
              return "DSERR_OTHERAPPHASPRIO";  // DSERR_OTHERAPPHASPRIO
            }
            if (error_code == -0x7787ff56) {
              return "DSERR_UNINITIALIZED";  // DSERR_UNINITIALIZED
            }
            if (error_code == -0x7787ff4c) {
              return "DSERR_BUFFERTOOSMALL";  // DSERR_BUFFERTOOSMALL
            }
          }
          else {
            if (error_code == -0x7787ff38) {
              return "DSERR_SENDLOOP";  // DSERR_SENDLOOP
            }
            if (error_code == -0x7787ff2e) {
              return "DSERR_BADSENDBUFFERGUID";  // DSERR_BADSENDBUFFERGUID
            }
            if (error_code == -0x7787eeff) {
              return "DMUS_E_DRIVER_FAILED";  // DMUS_E_DRIVER_FAILED
            }
            if (error_code == -0x7787eefe) {
              return "DMUS_E_PORTS_OPEN";  // DMUS_E_PORTS_OPEN
            }
          }
        }
        else if (error_code < -0x7787eee8) {
          if (error_code == -0x7787eee9) {
            return "DMUS_E_CHUNKNOTFOUND";  // DMUS_E_CHUNKNOTFOUND
          }
          if (error_code < -0x7787eeee) {
            if (error_code == -0x7787eeef) {
              return "DMUS_E_ALREADY_LOADED";  // DMUS_E_ALREADY_LOADED
            }
            if (error_code == -0x7787eefc) {
              return "DMUS_E_INSUFFICIENTBUFFER";  // DMUS_E_INSUFFICIENTBUFFER
            }
            if (error_code == -0x7787eefb) {
              return "DMUS_E_BUFFERNOTSET";  // DMUS_E_BUFFERNOTSET
            }
            if (error_code == -0x7787eefa) {
              return "DMUS_E_BUFFERNOTAVAILABLE";  // DMUS_E_BUFFERNOTAVAILABLE
            }
            if (error_code == -0x7787eef8) {
              return "DMUS_E_NOTADLSCOL";  // DMUS_E_NOTADLSCOL
            }
            if (error_code == -0x7787eef7) {
              return "DMUS_E_INVALIDOFFSET";  // DMUS_E_INVALIDOFFSET
            }
          }
          else {
            if (error_code == -0x7787eeed) {
              return "DMUS_E_INVALIDPOS";  // DMUS_E_INVALIDPOS
            }
            if (error_code == -0x7787eeec) {
              return "DMUS_E_INVALIDPATCH";  // DMUS_E_INVALIDPATCH
            }
            if (error_code == -0x7787eeeb) {
              return "DMUS_E_CANNOTSEEK";  // DMUS_E_CANNOTSEEK
            }
            if (error_code == -0x7787eeea) {
              return "DMUS_E_CANNOTWRITE";  // DMUS_E_CANNOTWRITE
            }
          }
        }
        else {
          if (error_code == -0x7787eee7) {
            return "DMUS_E_INVALID_DOWNLOADID";  // DMUS_E_INVALID_DOWNLOADID
          }
          if (error_code == -0x7787eee0) {
            return "DMUS_E_NOT_DOWNLOADED_TO_PORT";  // DMUS_E_NOT_DOWNLOADED_TO_PORT
          }
          if (error_code == -0x7787eedf) {
            return "DMUS_E_ALREADY_DOWNLOADED";  // DMUS_E_ALREADY_DOWNLOADED
          }
          if (error_code == -0x7787eede) {
            return "DMUS_E_UNKNOWN_PROPERTY";  // DMUS_E_UNKNOWN_PROPERTY
          }
          if (error_code == -0x7787eedd) {
            return "DMUS_E_SET_UNSUPPORTED";  // DMUS_E_SET_UNSUPPORTED
          }
          if (error_code == -0x7787eedc) {
            return "DMUS_E_GET_UNSUPPORTED";  // DMUS_E_GET_UNSUPPORTED
          }
          if (error_code == -0x7787eedb) {
            return "DMUS_E_NOTMONO";  // DMUS_E_NOTMONO
          }
          if (error_code == -0x7787eeda) {
            return "DMUS_E_BADARTICULATION";  // DMUS_E_BADARTICULATION
          }
          if (error_code == -0x7787eed9) {
            return "DMUS_E_BADINSTRUMENT";  // DMUS_E_BADINSTRUMENT
          }
        }
      }
      else {
        switch(error_code) {
        case -0x7787eed7:
          return "DMUS_E_NOARTICULATION";  // DMUS_E_NOARTICULATION
        case -0x7787eed6:
          return "DMUS_E_NOTPCM";  // DMUS_E_NOTPCM
        case -0x7787eed5:
          return "DMUS_E_BADWAVE";  // DMUS_E_BADWAVE
        case -0x7787eed4:
          return "DMUS_E_BADOFFSETTABLE";  // DMUS_E_BADOFFSETTABLE
        case -0x7787eed3:
          return "DMUS_E_UNKNOWNDOWNLOAD";  // DMUS_E_UNKNOWNDOWNLOAD
        case -0x7787eed2:
          return "DMUS_E_NOSYNTHSINK";  // DMUS_E_NOSYNTHSINK
        case -0x7787eed1:
          return "DMUS_E_ALREADYOPEN";  // DMUS_E_ALREADYOPEN
        case -0x7787eed0:
          return "DMUS_E_ALREADYCLOSED";  // DMUS_E_ALREADYCLOSED
        case -0x7787eecf:
          return "DMUS_E_SYNTHNOTCONFIGURED";  // DMUS_E_SYNTHNOTCONFIGURED
        case -0x7787eece:
          return "DMUS_E_SYNTHACTIVE";  // DMUS_E_SYNTHACTIVE
        case -0x7787eecd:
          return "DMUS_E_CANNOTREAD";  // DMUS_E_CANNOTREAD
        case -0x7787eecc:
          return "DMUS_E_DMUSIC_RELEASED";  // DMUS_E_DMUSIC_RELEASED
        case -0x7787eecb:
          return "DMUS_E_BUFFER_EMPTY";  // DMUS_E_BUFFER_EMPTY
        case -0x7787eeca:
          return "DMUS_E_BUFFER_FULL";  // DMUS_E_BUFFER_FULL
        case -0x7787eec9:
          return "DMUS_E_PORT_NOT_CAPTURE";  // DMUS_E_PORT_NOT_CAPTURE
        case -0x7787eec8:
          return "DMUS_E_PORT_NOT_RENDER";  // DMUS_E_PORT_NOT_RENDER
        case -0x7787eec7:
          return "DMUS_E_DSOUND_NOT_SET";  // DMUS_E_DSOUND_NOT_SET
        case -0x7787eec6:
          return "DMUS_E_ALREADY_ACTIVATED";  // DMUS_E_ALREADY_ACTIVATED
        case -0x7787eec5:
          return "DMUS_E_INVALIDBUFFER";  // DMUS_E_INVALIDBUFFER
        case -0x7787eec4:
          return "DMUS_E_WAVEFORMATNOTSUPPORTED";  // DMUS_E_WAVEFORMATNOTSUPPORTED
        case -0x7787eec3:
          return "DMUS_E_SYNTHINACTIVE";  // DMUS_E_SYNTHINACTIVE
        case -0x7787eec2:
          return "DMUS_E_DSOUND_ALREADY_SET";  // DMUS_E_DSOUND_ALREADY_SET
        case -0x7787eec1:
          return "DMUS_E_INVALID_EVENT";  // DMUS_E_INVALID_EVENT
        case -0x7787eeb0:
          return "DMUS_E_UNSUPPORTED_STREAM";  // DMUS_E_UNSUPPORTED_STREAM
        case -0x7787eeaf:
          return "DMUS_E_ALREADY_INITED";  // DMUS_E_ALREADY_INITED
        case -0x7787eeae:
          return "DMUS_E_INVALID_BAND";  // DMUS_E_INVALID_BAND
        case -0x7787eeab:
          return "DMUS_E_TRACK_HDR_NOT_FIRST_CK";  // DMUS_E_TRACK_HDR_NOT_FIRST_CK
        case -0x7787eeaa:
          return "DMUS_E_TOOL_HDR_NOT_FIRST_CK";  // DMUS_E_TOOL_HDR_NOT_FIRST_CK
        case -0x7787eea9:
          return "DMUS_E_INVALID_TRACK_HDR";  // DMUS_E_INVALID_TRACK_HDR
        case -0x7787eea8:
          return "DMUS_E_INVALID_TOOL_HDR";  // DMUS_E_INVALID_TOOL_HDR
        case -0x7787eea7:
          return "DMUS_E_ALL_TOOLS_FAILED";  // DMUS_E_ALL_TOOLS_FAILED
        case -0x7787eea0:
          return "DMUS_E_ALL_TRACKS_FAILED";  // DMUS_E_ALL_TRACKS_FAILED
        case -0x7787ee9f:
          return "DSERR_OBJECTNOTFOUND";  // DSERR_OBJECTNOTFOUND
        case -0x7787ee9e:
          return "DMUS_E_NOT_INIT";  // DMUS_E_NOT_INIT
        case -0x7787ee9d:
          return "DMUS_E_TYPE_DISABLED";  // DMUS_E_TYPE_DISABLED
        case -0x7787ee9c:
          return "DMUS_E_TYPE_UNSUPPORTED";  // DMUS_E_TYPE_UNSUPPORTED
        case -0x7787ee9b:
          return "DMUS_E_TIME_PAST";  // DMUS_E_TIME_PAST
        case -0x7787ee9a:
          return "DMUS_E_TRACK_NOT_FOUND";  // DMUS_E_TRACK_NOT_FOUND
        case -0x7787ee99:
          return "DMUS_E_TRACK_NO_CLOCKTIME_SUPPORT";  // DMUS_E_TRACK_NO_CLOCKTIME_SUPPORT
        case -0x7787ee90:
          return "DMUS_E_NO_MASTER_CLOCK";  // DMUS_E_NO_MASTER_CLOCK
        case -0x7787ee80:
          return "DMUS_E_LOADER_NOCLASSID";  // DMUS_E_LOADER_NOCLASSID
        }
      }
    }
    else if (error_code < 0x3f9) {
      if (error_code == 0x3f8) {
switchD_140003517_caseD_800703f8:
        return "ERROR_REGISTRY_IO_FAILED";  // ERROR_REGISTRY_IO_FAILED
      }
      if (error_code < 0x3c) {
        if (error_code == 0x3b) {
switchD_14000329a_caseD_8007003b:
          return "ERROR_UNEXP_NET_ERR";  // ERROR_UNEXP_NET_ERR
        }
        if (error_code < -0x3ff6fffe) {
          if (error_code == -0x3ff6ffff) {
            return "ERROR_AUDITING_DISABLED";  // ERROR_AUDITING_DISABLED
          }
          if (error_code < -0x7787edd0) {
            if (error_code == -0x7787edd1) {
              return "DMUS_E_INVALID_CONTAINER_OBJECT";  // DMUS_E_INVALID_CONTAINER_OBJECT
            }
            if (error_code < -0x7787ede6) {
              if (error_code == -0x7787ede7) {
                return "DMUS_E_INVALID_SCRIPTTRACK";  // DMUS_E_INVALID_SCRIPTTRACK
              }
              if (error_code < -0x7787edfa) {
                if (error_code == -0x7787edfb) {
                  return "DMUS_E_CANNOT_FREE";  // DMUS_E_CANNOT_FREE
                }
                if (error_code < -0x7787edff) {
                  if (error_code == -0x7787ee00) {
                    return "DMUS_E_INVALIDFILE";  // DMUS_E_INVALIDFILE
                  }
                  if (error_code == -0x7787ee7e) {
                    return "DMUS_E_LOADER_FAILEDOPEN";  // DMUS_E_LOADER_FAILEDOPEN
                  }
                  if (error_code == -0x7787ee7d) {
                    return "DMUS_E_LOADER_FORMATNOTSUPPORTED";  // DMUS_E_LOADER_FORMATNOTSUPPORTED
                  }
                  if (error_code == -0x7787ee7c) {
                    return "DMUS_E_LOADER_FAILEDCREATE";  // DMUS_E_LOADER_FAILEDCREATE
                  }
                  if (error_code == -0x7787ee7b) {
                    return "DMUS_E_LOADER_OBJECTNOTFOUND";  // DMUS_E_LOADER_OBJECTNOTFOUND
                  }
                  if (error_code == -0x7787ee7a) {
                    return "DMUS_E_LOADER_NOFILENAME";  // DMUS_E_LOADER_NOFILENAME
                  }
                }
                else {
                  if (error_code == -0x7787edff) {
                    return "DMUS_E_ALREADY_EXISTS";  // DMUS_E_ALREADY_EXISTS
                  }
                  if (error_code == -0x7787edfe) {
                    return "DMUS_E_OUT_OF_RANGE";  // DMUS_E_OUT_OF_RANGE
                  }
                  if (error_code == -0x7787edfd) {
                    return "DMUS_E_SEGMENT_INIT_FAILED";  // DMUS_E_SEGMENT_INIT_FAILED
                  }
                  if (error_code == -0x7787edfc) {
                    return "DMUS_E_ALREADY_SENT";  // DMUS_E_ALREADY_SENT
                  }
                }
              }
              else if (error_code < -0x7787edeb) {
                if (error_code == -0x7787edec) {
                  return "DMUS_E_SCRIPT_UNSUPPORTED_VARTYPE";  // DMUS_E_SCRIPT_UNSUPPORTED_VARTYPE
                }
                if (error_code == -0x7787edfa) {
                  return "DMUS_E_CANNOT_OPEN_PORT";  // DMUS_E_CANNOT_OPEN_PORT
                }
                if (error_code == -0x7787edf9) {
                  return "DMUS_E_CANNOT_CONVERT";  // DMUS_E_CANNOT_CONVERT
                }
                if (error_code == -0x7787edf0) {
                  return "DMUS_E_DESCEND_CHUNK_FAIL";  // DMUS_E_DESCEND_CHUNK_FAIL
                }
                if (error_code == -0x7787edef) {
                  return "DMUS_E_NOT_LOADED";  // DMUS_E_NOT_LOADED
                }
                if (error_code == -0x7787eded) {
                  return "DMUS_E_SCRIPT_LANGUAGE_INCOMPATIBLE";  // DMUS_E_SCRIPT_LANGUAGE_INCOMPATIBLE
                }
              }
              else {
                if (error_code == -0x7787edeb) {
                  return "DMUS_E_SCRIPT_ERROR_IN_SCRIPT";  // DMUS_E_SCRIPT_ERROR_IN_SCRIPT
                }
                if (error_code == -0x7787edea) {
                  return "DMUS_E_SCRIPT_CANTLOAD_OLEAUT32";  // DMUS_E_SCRIPT_CANTLOAD_OLEAUT32
                }
                if (error_code == -0x7787ede9) {
                  return "DMUS_E_SCRIPT_LOADSCRIPT_ERROR";  // DMUS_E_SCRIPT_LOADSCRIPT_ERROR
                }
                if (error_code == -0x7787ede8) {
                  return "DMUS_E_SCRIPT_INVALID_FILE";  // DMUS_E_SCRIPT_INVALID_FILE
                }
              }
            }
            else {
              switch(error_code) {
              case -0x7787ede6:
                return "DMUS_E_SCRIPT_VARIABLE_NOT_FOUND";  // DMUS_E_SCRIPT_VARIABLE_NOT_FOUND
              case -0x7787ede5:
                return "DMUS_E_SCRIPT_ROUTINE_NOT_FOUND";  // DMUS_E_SCRIPT_ROUTINE_NOT_FOUND
              case -0x7787ede4:
                return "DMUS_E_SCRIPT_CONTENT_READONLY";  // DMUS_E_SCRIPT_CONTENT_READONLY
              case -0x7787ede3:
                return "DMUS_E_SCRIPT_NOT_A_REFERENCE";  // DMUS_E_SCRIPT_NOT_A_REFERENCE
              case -0x7787ede2:
                return "DMUS_E_SCRIPT_VALUE_NOT_SUPPORTED";  // DMUS_E_SCRIPT_VALUE_NOT_SUPPORTED
              case -0x7787ede0:
                return "DMUS_E_INVALID_SEGMENTTRIGGERTRACK";  // DMUS_E_INVALID_SEGMENTTRIGGERTRACK
              case -0x7787eddf:
                return "DMUS_E_INVALID_LYRICSTRACK";  // DMUS_E_INVALID_LYRICSTRACK
              case -0x7787edde:
                return "DMUS_E_INVALID_PARAMCONTROLTRACK";  // DMUS_E_INVALID_PARAMCONTROLTRACK
              case -0x7787eddd:
                return "DMUS_E_AUDIOVBSCRIPT_SYNTAXERROR";  // DMUS_E_AUDIOVBSCRIPT_SYNTAXERROR
              case -0x7787eddc:
                return "DMUS_E_AUDIOVBSCRIPT_RUNTIMEERROR";  // DMUS_E_AUDIOVBSCRIPT_RUNTIMEERROR
              case -0x7787eddb:
                return "DMUS_E_AUDIOVBSCRIPT_OPERATIONFAILURE";  // DMUS_E_AUDIOVBSCRIPT_OPERATIONFAILURE
              case -0x7787edda:
                return "DMUS_E_AUDIOPATHS_NOT_VALID";  // DMUS_E_AUDIOPATHS_NOT_VALID
              case -0x7787edd9:
                return "DMUS_E_AUDIOPATHS_IN_USE";  // DMUS_E_AUDIOPATHS_IN_USE
              case -0x7787edd8:
                return "DMUS_E_NO_AUDIOPATH_CONFIG";  // DMUS_E_NO_AUDIOPATH_CONFIG
              case -0x7787edd7:
                return "DMUS_E_AUDIOPATH_INACTIVE";  // DMUS_E_AUDIOPATH_INACTIVE
              case -0x7787edd6:
                return "DMUS_E_AUDIOPATH_NOBUFFER";  // DMUS_E_AUDIOPATH_NOBUFFER
              case -0x7787edd5:
                return "DMUS_E_AUDIOPATH_NOPORT";  // DMUS_E_AUDIOPATH_NOPORT
              case -0x7787edd4:
                return "DMUS_E_NO_AUDIOPATH";  // DMUS_E_NO_AUDIOPATH
              case -0x7787edd3:
                return "DMUS_E_INVALIDCHUNK";  // DMUS_E_INVALIDCHUNK
              case -0x7787edd2:
                return "DMUS_E_AUDIOPATH_NOGLOBALFXBUFFER";  // DMUS_E_AUDIOPATH_NOGLOBALFXBUFFER
              }
            }
          }
          else if (error_code < -0x7538ffef) {
            if (error_code == -0x7538fff0) {
              return "XACTENGINE_E_READFILE";  // XACTENGINE_E_READFILE
            }
            if (error_code < -0x7538fff9) {
              if (error_code == -0x7538fffa) {
                return "XACTENGINE_E_INVALIDUSAGE";  // XACTENGINE_E_INVALIDUSAGE
              }
              if (error_code < -0x7538fffe) {
                if (error_code == -0x7538ffff) {
                  return "XACTENGINE_E_ALREADYINITIALIZED";  // XACTENGINE_E_ALREADYINITIALIZED
                }
                if (error_code == -0x7769ffff) {
                  return "XAUDIO2_E_INVALID_CALL";  // XAUDIO2_E_INVALID_CALL
                }
                if (error_code == -0x7769fffe) {
                  return "XAUDIO2_E_XMA_DECODER_ERROR";  // XAUDIO2_E_XMA_DECODER_ERROR
                }
                if (error_code == -0x7769fffd) {
                  return "XAUDIO2_E_XAPO_CREATION_FAILED";  // XAUDIO2_E_XAPO_CREATION_FAILED
                }
                if (error_code == -0x7769fffc) {
                  return "XAUDIO2_E_DEVICE_INVALIDATED";  // XAUDIO2_E_DEVICE_INVALIDATED
                }
                if (error_code == -0x7768ffff) {
                  return "XAPO_E_FORMAT_UNSUPPORTED";  // XAPO_E_FORMAT_UNSUPPORTED
                }
              }
              else {
                if (error_code == -0x7538fffe) {
                  return "XACTENGINE_E_NOTINITIALIZED";  // XACTENGINE_E_NOTINITIALIZED
                }
                if (error_code == -0x7538fffd) {
                  return "XACTENGINE_E_EXPIRED";  // XACTENGINE_E_EXPIRED
                }
                if (error_code == -0x7538fffc) {
                  return "XACTENGINE_E_NONOTIFICATIONCALLBACK";  // XACTENGINE_E_NONOTIFICATIONCALLBACK
                }
                if (error_code == -0x7538fffb) {
                  return "XACTENGINE_E_NOTIFICATIONREGISTERED";  // XACTENGINE_E_NOTIFICATIONREGISTERED
                }
              }
            }
            else {
              if (error_code == -0x7538fff9) {
                return "XACTENGINE_E_INVALIDDATA";  // XACTENGINE_E_INVALIDDATA
              }
              if (error_code == -0x7538fff8) {
                return "XACTENGINE_E_INSTANCELIMITFAILTOPLAY";  // XACTENGINE_E_INSTANCELIMITFAILTOPLAY
              }
              if (error_code == -0x7538fff7) {
                return "XACTENGINE_E_NOGLOBALSETTINGS";  // XACTENGINE_E_NOGLOBALSETTINGS
              }
              if (error_code == -0x7538fff6) {
                return "XACTENGINE_E_INVALIDVARIABLEINDEX";  // XACTENGINE_E_INVALIDVARIABLEINDEX
              }
              if (error_code == -0x7538fff5) {
                return "XACTENGINE_E_INVALIDCATEGORY";  // XACTENGINE_E_INVALIDCATEGORY
              }
              if (error_code == -0x7538fff4) {
                return "XACTENGINE_E_INVALIDCUEINDEX";  // XACTENGINE_E_INVALIDCUEINDEX
              }
              if (error_code == -0x7538fff3) {
                return "XACTENGINE_E_INVALIDWAVEINDEX";  // XACTENGINE_E_INVALIDWAVEINDEX
              }
              if (error_code == -0x7538fff2) {
                return "XACTENGINE_E_INVALIDTRACKINDEX";  // XACTENGINE_E_INVALIDTRACKINDEX
              }
              if (error_code == -0x7538fff1) {
                return "XACTENGINE_E_INVALIDSOUNDOFFSETORINDEX";  // XACTENGINE_E_INVALIDSOUNDOFFSETORINDEX
              }
            }
          }
          else if (error_code < -0x7538fefe) {
            if (error_code == -0x7538feff) {
              return "XACTENGINE_E_AUDITION_WRITEFILE";  // XACTENGINE_E_AUDITION_WRITEFILE
            }
            switch(error_code) {
            case -0x7538ffef:
              return "XACTENGINE_E_UNKNOWNEVENT";  // XACTENGINE_E_UNKNOWNEVENT
            case -0x7538ffee:
              return "XACTENGINE_E_INCALLBACK";  // XACTENGINE_E_INCALLBACK
            case -0x7538ffed:
              return "XACTENGINE_E_NOWAVEBANK";  // XACTENGINE_E_NOWAVEBANK
            case -0x7538ffec:
              return "XACTENGINE_E_SELECTVARIATION";  // XACTENGINE_E_SELECTVARIATION
            case -0x7538ffeb:
              return "XACTENGINE_E_MULTIPLEAUDITIONENGINES";  // XACTENGINE_E_MULTIPLEAUDITIONENGINES
            case -0x7538ffea:
              return "XACTENGINE_E_WAVEBANKNOTPREPARED";  // XACTENGINE_E_WAVEBANKNOTPREPARED
            case -0x7538ffe9:
              return "XACTENGINE_E_NORENDERER";  // XACTENGINE_E_NORENDERER
            case -0x7538ffe8:
              return "XACTENGINE_E_INVALIDENTRYCOUNT";  // XACTENGINE_E_INVALIDENTRYCOUNT
            case -0x7538ffe7:
              return "XACTENGINE_E_SEEKTIMEBEYONDCUEEND";  // XACTENGINE_E_SEEKTIMEBEYONDCUEEND
            case -0x7538ffe6:
              return "XACTENGINE_E_SEEKTIMEBEYONDWAVEEND";  // XACTENGINE_E_SEEKTIMEBEYONDWAVEEND
            case -0x7538ffe5:
              return "XACTENGINE_E_NOFRIENDLYNAMES";  // XACTENGINE_E_NOFRIENDLYNAMES
            }
          }
          else {
            if (error_code == -0x7538fefe) {
              return "XACTENGINE_E_AUDITION_NOSOUNDBANK";  // XACTENGINE_E_AUDITION_NOSOUNDBANK
            }
            if (error_code == -0x7538fefd) {
              return "XACTENGINE_E_AUDITION_INVALIDRPCINDEX";  // XACTENGINE_E_AUDITION_INVALIDRPCINDEX
            }
            if (error_code == -0x7538fefc) {
              return "XACTENGINE_E_AUDITION_MISSINGDATA";  // XACTENGINE_E_AUDITION_MISSINGDATA
            }
            if (error_code == -0x7538fefb) {
              return "XACTENGINE_E_AUDITION_UNKNOWNCOMMAND";  // XACTENGINE_E_AUDITION_UNKNOWNCOMMAND
            }
            if (error_code == -0x7538fefa) {
              return "XACTENGINE_E_AUDITION_INVALIDDSPINDEX";  // XACTENGINE_E_AUDITION_INVALIDDSPINDEX
            }
            if (error_code == -0x7538fef9) {
              return "XACTENGINE_E_AUDITION_MISSINGWAVE";  // XACTENGINE_E_AUDITION_MISSINGWAVE
            }
            if (error_code == -0x7538fef8) {
              return "XACTENGINE_E_AUDITION_CREATEDIRECTORYFAILED";  // XACTENGINE_E_AUDITION_CREATEDIRECTORYFAILED
            }
            if (error_code == -0x7538fef7) {
              return "XACTENGINE_E_AUDITION_INVALIDSESSION";  // XACTENGINE_E_AUDITION_INVALIDSESSION
            }
          }
        }
        else if (error_code < 6) {
          if (error_code == 5) {
            return "ERROR_ACCESS_DENIED";  // ERROR_ACCESS_DENIED
          }
          if (error_code < -0x3788f433) {
            if (error_code == -0x3788f434) {
              return "D3DXERR_UNSUPPORTEDFILEFORMAT";  // D3DXERR_UNSUPPORTEDFILEFORMAT
            }
            if (error_code < -0x3788f43e) {
              if (error_code == -0x3788f43f) {
                return "D3DXERR_COULDNTUPDATECAPS";  // D3DXERR_COULDNTUPDATECAPS
              }
              if (error_code < -0x3788f443) {
                if (error_code == -0x3788f444) {
                  return "D3DXERR_NODIRECT3DAVAILABLE";  // D3DXERR_NODIRECT3DAVAILABLE
                }
                if (error_code == -0x3ff6fffe) {
                  return "ERROR_ALL_SIDS_FILTERED";  // ERROR_ALL_SIDS_FILTERED
                }
                if (error_code == -0x3788f448) {
                  return "D3DXERR_NOMEMORY";  // D3DXERR_NOMEMORY
                }
                if (error_code == -0x3788f447) {
                  return "D3DXERR_NULLPOINTER";  // D3DXERR_NULLPOINTER
                }
                if (error_code == -0x3788f446) {
                  return "D3DXERR_INVALIDD3DXDEVICEINDEX";  // D3DXERR_INVALIDD3DXDEVICEINDEX
                }
                if (error_code == -0x3788f445) {
                  return "D3DXERR_NODIRECTDRAWAVAILABLE";  // D3DXERR_NODIRECTDRAWAVAILABLE
                }
              }
              else {
                if (error_code == -0x3788f443) {
                  return "D3DXERR_NODIRECT3DDEVICEAVAILABLE";  // D3DXERR_NODIRECT3DDEVICEAVAILABLE
                }
                if (error_code == -0x3788f442) {
                  return "D3DXERR_NOPRIMARYAVAILABLE";  // D3DXERR_NOPRIMARYAVAILABLE
                }
                if (error_code == -0x3788f441) {
                  return "D3DXERR_NOZBUFFERAVAILABLE";  // D3DXERR_NOZBUFFERAVAILABLE
                }
                if (error_code == -0x3788f440) {
                  return "D3DXERR_NOBACKBUFFERAVAILABLE";  // D3DXERR_NOBACKBUFFERAVAILABLE
                }
              }
            }
            else {
              switch(error_code) {
              case -0x3788f43e:
                return "D3DXERR_NOZBUFFER";  // D3DXERR_NOZBUFFER
              case -0x3788f43d:
                return "D3DXERR_INVALIDMODE";  // D3DXERR_INVALIDMODE
              case -0x3788f43c:
                return "D3DXERR_INVALIDPARAMETER";  // D3DXERR_INVALIDPARAMETER
              case -0x3788f43b:
                return "D3DXERR_INITFAILED";  // D3DXERR_INITFAILED
              case -0x3788f43a:
                return "D3DXERR_STARTUPFAILED";  // D3DXERR_STARTUPFAILED
              case -0x3788f439:
                return "D3DXERR_D3DXNOTSTARTEDYET";  // D3DXERR_D3DXNOTSTARTEDYET
              case -0x3788f438:
                return "D3DXERR_NOTINITIALIZED";  // D3DXERR_NOTINITIALIZED
              case -0x3788f437:
                return "D3DXERR_FAILEDDRAWTEXT";  // D3DXERR_FAILEDDRAWTEXT
              case -0x3788f436:
                return "D3DXERR_BADD3DXCONTEXT";  // D3DXERR_BADD3DXCONTEXT
              case -0x3788f435:
                return "D3DXERR_CAPSNOTSUPPORTED";  // D3DXERR_CAPSNOTSUPPORTED
              }
            }
          }
          else if (error_code < 1) {
            if (error_code == 0) {
              return "S_OK";  // S_OK
            }
            switch(error_code) {
            case -0x3788f433:
              return "D3DXERR_IFLERROR";  // D3DXERR_IFLERROR
            case -0x3788f432:
              return "D3DXERR_FAILEDGETCAPS";  // D3DXERR_FAILEDGETCAPS
            case -0x3788f431:
              return "D3DXERR_CANNOTRESIZEFULLSCREEN";  // D3DXERR_CANNOTRESIZEFULLSCREEN
            case -0x3788f430:
              return "D3DXERR_CANNOTRESIZENONWINDOWED";  // D3DXERR_CANNOTRESIZENONWINDOWED
            case -0x3788f42f:
              return "D3DXERR_FRONTBUFFERALREADYEXISTS";  // D3DXERR_FRONTBUFFERALREADYEXISTS
            case -0x3788f42e:
              return "D3DXERR_FULLSCREENPRIMARYEXISTS";  // D3DXERR_FULLSCREENPRIMARYEXISTS
            case -0x3788f42d:
              return "D3DXERR_GETDCFAILED";  // D3DXERR_GETDCFAILED
            case -0x3788f42c:
              return "D3DXERR_BITBLTFAILED";  // D3DXERR_BITBLTFAILED
            case -0x3788f42b:
              return "D3DXERR_NOTEXTURE";  // D3DXERR_NOTEXTURE
            case -0x3788f42a:
              return "D3DXERR_MIPLEVELABSENT";  // D3DXERR_MIPLEVELABSENT
            case -0x3788f429:
              return "D3DXERR_SURFACENOTPALETTED";  // D3DXERR_SURFACENOTPALETTED
            case -0x3788f428:
              return "D3DXERR_ENUMFORMATSFAILED";  // D3DXERR_ENUMFORMATSFAILED
            case -0x3788f427:
              return "D3DXERR_COLORDEPTHTOOLOW";  // D3DXERR_COLORDEPTHTOOLOW
            case -0x3788f426:
              return "D3DXERR_INVALIDFILEFORMAT";  // D3DXERR_INVALIDFILEFORMAT
            case -0x3788f425:
              return "D3DXERR_NOMATCHFOUND";  // D3DXERR_NOMATCHFOUND
            }
          }
          else {
            if (error_code == 1) {
              return "S_FALSE";  // S_FALSE
            }
            if (error_code == 2) {
LAB_140007d38:
              return "ERROR_FILE_NOT_FOUND";  // ERROR_FILE_NOT_FOUND
            }
            if (error_code == 3) {
LAB_1400031db:
              return "ERROR_PATH_NOT_FOUND";  // ERROR_PATH_NOT_FOUND
            }
            if (error_code == 4) goto LAB_140007d30;
          }
        }
        else if (error_code < 0x1b) {
          if (error_code == 0x1a) goto switchD_14000329a_caseD_8007001a;
          if (error_code < 0x11) {
            if (error_code == 0x10) goto switchD_14000329a_caseD_80070010;
            if (error_code < 0xc) {
              if (error_code == 0xb) {
LAB_140007dba:
                return "ERROR_BAD_FORMAT";  // ERROR_BAD_FORMAT
              }
              if (error_code == 6) {
                return "ERROR_INVALID_HANDLE";  // ERROR_INVALID_HANDLE
              }
              if (error_code == 7) goto LAB_140007daa;
              if (error_code == 8) goto LAB_140007da2;
              if (error_code == 9) goto LAB_140007d9a;
              if (error_code == 10) goto LAB_140007d92;
            }
            else {
              if (error_code == 0xc) {
LAB_140007dee:
                return "ERROR_INVALID_ACCESS & DIERR_NOTACQUIRED";  // ERROR_INVALID_ACCESS & DIERR_NOTACQUIRED
              }
              if (error_code == 0xd) {
LAB_140003257:
                return "ERROR_INVALID_DATA";  // ERROR_INVALID_DATA
              }
              if (error_code == 0xe) {
                return "ERROR_OUTOFMEMORY";  // ERROR_OUTOFMEMORY
              }
              if (error_code == 0xf) goto switchD_14000329a_caseD_8007000f;
            }
          }
          else {
            if (error_code == 0x11) goto switchD_14000329a_caseD_80070011;
            if (error_code == 0x12) goto switchD_14000329a_caseD_80070012;
            if (error_code == 0x13) goto switchD_14000329a_caseD_80070013;
            if (error_code == 0x14) goto switchD_14000329a_caseD_80070014;
            if (error_code == 0x15) goto switchD_14000329a_caseD_80070015;
            if (error_code == 0x16) goto switchD_14000329a_caseD_80070016;
            if (error_code == 0x17) goto switchD_14000329a_caseD_80070017;
            if (error_code == 0x18) goto switchD_14000329a_caseD_80070018;
            if (error_code == 0x19) goto switchD_14000329a_caseD_80070019;
          }
        }
        else if (error_code < 0x28) {
          if (error_code == 0x27) goto switchD_14000329a_caseD_80070027;
          if (error_code < 0x21) {
            if (error_code == 0x20) goto switchD_14000329a_caseD_80070020;
            if (error_code == 0x1b) goto switchD_14000329a_caseD_8007001b;
            if (error_code == 0x1c) goto switchD_14000329a_caseD_8007001c;
            if (error_code == 0x1d) goto switchD_14000329a_caseD_8007001d;
            if (error_code == 0x1e) goto switchD_14000329a_caseD_8007001e;
            if (error_code == 0x1f) goto switchD_14000329a_caseD_8007001f;
          }
          else {
            if (error_code == 0x21) goto switchD_14000329a_caseD_80070021;
            if (error_code == 0x22) goto switchD_14000329a_caseD_80070022;
            if (error_code == 0x24) goto switchD_14000329a_caseD_80070024;
            if (error_code == 0x26) goto switchD_14000329a_caseD_80070026;
          }
        }
        else {
          if (error_code == 0x32) goto switchD_14000329a_caseD_80070032;
          if (error_code == 0x33) goto switchD_14000329a_caseD_80070033;
          if (error_code == 0x34) goto switchD_14000329a_caseD_80070034;
          if (error_code == 0x35) goto switchD_14000329a_caseD_80070035;
          if (error_code == 0x36) goto switchD_14000329a_caseD_80070036;
          if (error_code == 0x37) goto switchD_14000329a_caseD_80070037;
          if (error_code == 0x38) goto switchD_14000329a_caseD_80070038;
          if (error_code == 0x39) goto switchD_14000329a_caseD_80070039;
          if (error_code == 0x3a) goto switchD_14000329a_caseD_8007003a;
        }
      }
      else if (error_code < 0xf1) {
        if (error_code == 0xf0) goto LAB_1400086d7;
        if (error_code < 0x8f) {
          if (error_code == 0x8e) goto switchD_1400032c7_caseD_8007008e;
          if (error_code < 0x6e) {
            if (error_code == 0x6d) goto switchD_1400032c7_caseD_8007006d;
            if (error_code < 0x54) {
              if (error_code == 0x53) goto switchD_1400032c7_caseD_80070053;
              if (error_code < 0x44) {
                if (error_code == 0x43) goto LAB_14000804d;
                if (error_code == 0x3c) goto switchD_14000329a_caseD_8007003c;
                if (error_code == 0x3d) goto switchD_14000329a_caseD_8007003d;
                if (error_code == 0x3e) goto switchD_14000329a_caseD_8007003e;
                if (error_code == 0x3f) goto switchD_14000329a_caseD_8007003f;
                if (error_code == 0x40) goto switchD_14000329a_caseD_80070040;
                if (error_code == 0x41) goto switchD_14000329a_caseD_80070041;
                if (error_code == 0x42) goto switchD_14000329a_caseD_80070042;
              }
              else {
                if (error_code == 0x44) goto switchD_1400032c7_caseD_80070044;
                if (error_code == 0x45) goto switchD_1400032c7_caseD_80070045;
                if (error_code == 0x46) goto switchD_1400032c7_caseD_80070046;
                if (error_code == 0x47) goto switchD_1400032c7_caseD_80070047;
                if (error_code == 0x48) goto switchD_1400032c7_caseD_80070048;
                if (error_code == 0x50) goto switchD_1400032c7_caseD_80070050;
                if (error_code == 0x52) goto switchD_1400032c7_caseD_80070052;
              }
            }
            else if (error_code < 0x66) {
              if (error_code == 0x65) goto switchD_1400032c7_caseD_80070065;
              if (error_code == 0x54) goto switchD_1400032c7_caseD_80070054;
              if (error_code == 0x55) goto switchD_1400032c7_caseD_80070055;
              if (error_code == 0x56) goto switchD_1400032c7_caseD_80070056;
              if (error_code == 0x57) {
                return "ERROR_INVALID_PARAMETER";  // ERROR_INVALID_PARAMETER
              }
              if (error_code == 0x58) goto switchD_1400032c7_caseD_80070058;
              if (error_code == 0x59) goto switchD_1400032c7_caseD_80070059;
              if (error_code == 100) goto switchD_1400032c7_caseD_80070064;
            }
            else {
              if (error_code == 0x66) goto switchD_1400032c7_caseD_80070066;
              if (error_code == 0x67) goto switchD_1400032c7_caseD_80070067;
              if (error_code == 0x68) goto switchD_1400032c7_caseD_80070068;
              if (error_code == 0x69) goto switchD_1400032c7_caseD_80070069;
              if (error_code == 0x6a) goto switchD_1400032c7_caseD_8007006a;
              if (error_code == 0x6b) goto switchD_1400032c7_caseD_8007006b;
              if (error_code == 0x6c) goto switchD_1400032c7_caseD_8007006c;
            }
          }
          else if (error_code < 0x80) {
            if (error_code == 0x7f) goto switchD_1400032c7_caseD_8007007f;
            if (error_code < 0x78) {
              if (error_code == 0x77) goto switchD_1400032c7_caseD_80070077;
              if (error_code == 0x6e) goto switchD_1400032c7_caseD_8007006e;
              if (error_code == 0x6f) goto switchD_1400032c7_caseD_8007006f;
              if (error_code == 0x70) goto switchD_1400032c7_caseD_80070070;
              if (error_code == 0x71) goto switchD_1400032c7_caseD_80070071;
              if (error_code == 0x72) goto switchD_1400032c7_caseD_80070072;
              if (error_code == 0x75) goto switchD_1400032c7_caseD_80070075;
              if (error_code == 0x76) goto switchD_1400032c7_caseD_80070076;
            }
            else {
              if (error_code == 0x78) goto switchD_1400032c7_caseD_80070078;
              if (error_code == 0x79) goto switchD_1400032c7_caseD_80070079;
              if (error_code == 0x7a) goto switchD_1400032c7_caseD_8007007a;
              if (error_code == 0x7b) goto switchD_1400032c7_caseD_8007007b;
              if (error_code == 0x7c) goto switchD_1400032c7_caseD_8007007c;
              if (error_code == 0x7d) goto switchD_1400032c7_caseD_8007007d;
              if (error_code == 0x7e) goto switchD_1400032c7_caseD_8007007e;
            }
          }
          else if (error_code < 0x88) {
            if (error_code == 0x87) goto switchD_1400032c7_caseD_80070087;
            if (error_code == 0x80) goto switchD_1400032c7_caseD_80070080;
            if (error_code == 0x81) goto switchD_1400032c7_caseD_80070081;
            if (error_code == 0x82) goto switchD_1400032c7_caseD_80070082;
            if (error_code == 0x83) goto switchD_1400032c7_caseD_80070083;
            if (error_code == 0x84) goto switchD_1400032c7_caseD_80070084;
            if (error_code == 0x85) goto switchD_1400032c7_caseD_80070085;
            if (error_code == 0x86) goto switchD_1400032c7_caseD_80070086;
          }
          else {
            if (error_code == 0x88) goto switchD_1400032c7_caseD_80070088;
            if (error_code == 0x89) goto switchD_1400032c7_caseD_80070089;
            if (error_code == 0x8a) goto switchD_1400032c7_caseD_8007008a;
            if (error_code == 0x8b) goto switchD_1400032c7_caseD_8007008b;
            if (error_code == 0x8c) goto switchD_1400032c7_caseD_8007008c;
            if (error_code == 0x8d) goto switchD_1400032c7_caseD_8007008d;
          }
        }
        else if (error_code < 0xbd) {
          if (error_code == 0xbc) goto switchD_14000330b_caseD_800700bc;
          if (error_code < 0x9f) {
            if (error_code == 0x9e) goto switchD_1400032c7_caseD_8007009e;
            if (error_code < 0x97) {
              if (error_code == 0x96) goto switchD_1400032c7_caseD_80070096;
              if (error_code == 0x8f) goto switchD_1400032c7_caseD_8007008f;
              if (error_code == 0x90) goto switchD_1400032c7_caseD_80070090;
              if (error_code == 0x91) goto switchD_1400032c7_caseD_80070091;
              if (error_code == 0x92) goto switchD_1400032c7_caseD_80070092;
              if (error_code == 0x93) goto switchD_1400032c7_caseD_80070093;
              if (error_code == 0x94) goto switchD_1400032c7_caseD_80070094;
              if (error_code == 0x95) goto switchD_1400032c7_caseD_80070095;
            }
            else {
              if (error_code == 0x97) goto switchD_1400032c7_caseD_80070097;
              if (error_code == 0x98) goto switchD_1400032c7_caseD_80070098;
              if (error_code == 0x99) goto switchD_1400032c7_caseD_80070099;
              if (error_code == 0x9a) goto switchD_1400032c7_caseD_8007009a;
              if (error_code == 0x9b) goto switchD_1400032c7_caseD_8007009b;
              if (error_code == 0x9c) goto switchD_1400032c7_caseD_8007009c;
              if (error_code == 0x9d) goto switchD_1400032c7_caseD_8007009d;
            }
          }
          else if (error_code < 0xae) {
            if (error_code == 0xad) goto switchD_1400032c7_caseD_800700ad;
            if (error_code == 0x9f) goto switchD_1400032c7_caseD_8007009f;
            if (error_code == 0xa0) goto switchD_1400032c7_caseD_800700a0;
            if (error_code == 0xa1) goto switchD_1400032c7_caseD_800700a1;
            if (error_code == 0xa2) goto switchD_1400032c7_caseD_800700a2;
            if (error_code == 0xa4) goto switchD_1400032c7_caseD_800700a4;
            if (error_code == 0xa7) goto switchD_1400032c7_caseD_800700a7;
            if (error_code == 0xaa) goto switchD_1400032c7_caseD_800700aa;
          }
          else {
            if (error_code == 0xae) goto switchD_1400032c7_caseD_800700ae;
            if (error_code == 0xb4) goto switchD_1400032c7_caseD_800700b4;
            if (error_code == 0xb6) goto switchD_1400032c7_caseD_800700b6;
            if (error_code == 0xb7) goto LAB_1400084f3;
            if (error_code == 0xba) goto switchD_14000330b_caseD_800700ba;
            if (error_code == 0xbb) goto switchD_14000330b_caseD_800700bb;
          }
        }
        else if (error_code < 0xce) {
          if (error_code == 0xcd) goto switchD_14000330b_caseD_800700cd;
          if (error_code < 0xc5) {
            if (error_code == 0xc4) goto switchD_14000330b_caseD_800700c4;
            if (error_code == 0xbd) goto switchD_14000330b_caseD_800700bd;
            if (error_code == 0xbe) goto switchD_14000330b_caseD_800700be;
            if (error_code == 0xbf) goto switchD_14000330b_caseD_800700bf;
            if (error_code == 0xc0) goto switchD_14000330b_caseD_800700c0;
            if (error_code == 0xc1) goto switchD_14000330b_caseD_800700c1;
            if (error_code == 0xc2) goto switchD_14000330b_caseD_800700c2;
            if (error_code == 0xc3) goto switchD_14000330b_caseD_800700c3;
          }
          else {
            if (error_code == 0xc5) goto switchD_14000330b_caseD_800700c5;
            if (error_code == 0xc6) goto switchD_14000330b_caseD_800700c6;
            if (error_code == 199) goto switchD_14000330b_caseD_800700c7;
            if (error_code == 200) {
              return "ERROR_RING2SEG_MUST_BE_MOVABLE";  // ERROR_RING2SEG_MUST_BE_MOVABLE
            }
            if (error_code == 0xc9) {
              return "ERROR_RELOC_CHAIN_XEEDS_SEGLIM";  // ERROR_RELOC_CHAIN_XEEDS_SEGLIM
            }
            if (error_code == 0xca) goto switchD_14000330b_caseD_800700ca;
            if (error_code == 0xcb) goto switchD_14000330b_caseD_800700cb;
          }
        }
        else if (error_code < 0xd8) {
          if (error_code == 0xd7) goto switchD_14000330b_caseD_800700d7;
          if (error_code == 0xce) goto switchD_14000330b_caseD_800700ce;
          if (error_code == 0xcf) goto switchD_14000330b_caseD_800700cf;
          if (error_code == 0xd0) goto switchD_14000330b_caseD_800700d0;
          if (error_code == 0xd1) goto switchD_14000330b_caseD_800700d1;
          if (error_code == 0xd2) goto switchD_14000330b_caseD_800700d2;
          if (error_code == 0xd4) goto switchD_14000330b_caseD_800700d4;
          if (error_code == 0xd6) goto switchD_14000330b_caseD_800700d6;
        }
        else {
          if (error_code == 0xd8) goto switchD_14000330b_caseD_800700d8;
          if (error_code == 0xe6) goto switchD_14000330b_caseD_800700e6;
          if (error_code == 0xe7) goto switchD_14000330b_caseD_800700e7;
          if (error_code == 0xe8) goto switchD_14000330b_caseD_800700e8;
          if (error_code == 0xe9) goto switchD_14000330b_caseD_800700e9;
          if (error_code == 0xea) goto switchD_14000330b_caseD_800700ea;
        }
      }
      else if (error_code < 0x219) {
        if (error_code == 0x218) {
LAB_140008841:
          return "ERROR_PIPE_LISTENING";  // ERROR_PIPE_LISTENING
        }
        if (error_code < 0x121) {
          if (error_code == 0x120) {
LAB_1400087a4:
            return "ERROR_NOT_OWNER";  // ERROR_NOT_OWNER
          }
          if (error_code < 0x10c) {
            if (error_code == 0x10b) {
LAB_140008758:
              return "ERROR_DIRECTORY";  // ERROR_DIRECTORY
            }
            if (error_code == 0xfe) {
LAB_140008750:
              return "ERROR_INVALID_EA_NAME";  // ERROR_INVALID_EA_NAME
            }
            if (error_code == 0xff) {
LAB_140008748:
              return "ERROR_EA_LIST_INCONSISTENT";  // ERROR_EA_LIST_INCONSISTENT
            }
            if (error_code == 0x102) {
LAB_140008740:
              return "WAIT_TIMEOUT";  // WAIT_TIMEOUT
            }
            if (error_code == 0x103) {
LAB_140008738:
              return "ERROR_NO_MORE_ITEMS & DIERR_NOMOREITEMS";  // ERROR_NO_MORE_ITEMS & DIERR_NOMOREITEMS
            }
            if (error_code == 0x10a) {
LAB_140008730:
              return "ERROR_CANNOT_COPY";  // ERROR_CANNOT_COPY
            }
          }
          else {
            if (error_code == 0x113) {
LAB_14000879c:
              return "ERROR_EAS_DIDNT_FIT";  // ERROR_EAS_DIDNT_FIT
            }
            if (error_code == 0x114) {
LAB_1400033b5:
              return "ERROR_EA_FILE_CORRUPT";  // ERROR_EA_FILE_CORRUPT
            }
            if (error_code == 0x115) goto LAB_140008794;
            if (error_code == 0x116) goto LAB_14000878c;
            if (error_code == 0x11a) goto LAB_140008784;
          }
        }
        else if (error_code < 0x130) {
          if (error_code == 0x12f) {
LAB_1400087fb:
            return "ERROR_DELETE_PENDING";  // ERROR_DELETE_PENDING
          }
          if (error_code == 0x12a) {
LAB_1400087f3:
            return "ERROR_TOO_MANY_POSTS";  // ERROR_TOO_MANY_POSTS
          }
          if (error_code == 299) {
LAB_1400087eb:
            return "ERROR_PARTIAL_COPY";  // ERROR_PARTIAL_COPY
          }
          if (error_code == 300) {
LAB_1400087e3:
            return "ERROR_OPLOCK_NOT_GRANTED";  // ERROR_OPLOCK_NOT_GRANTED
          }
          if (error_code == 0x12d) {
LAB_140003411:
            return "ERROR_INVALID_OPLOCK_PROTOCOL";  // ERROR_INVALID_OPLOCK_PROTOCOL
          }
          if (error_code == 0x12e) goto LAB_1400087db;
        }
        else {
          if (error_code == 0x13d) {
LAB_140008839:
            return "ERROR_MR_MID_NOT_FOUND";  // ERROR_MR_MID_NOT_FOUND
          }
          if (error_code == 0x1e7) {
LAB_140008831:
            return "ERROR_INVALID_ADDRESS";  // ERROR_INVALID_ADDRESS
          }
          if (error_code == 0x216) {
LAB_140008829:
            return "ERROR_ARITHMETIC_OVERFLOW";  // ERROR_ARITHMETIC_OVERFLOW
          }
          if (error_code == 0x217) {
LAB_140008821:
            return "ERROR_PIPE_CONNECTED";  // ERROR_PIPE_CONNECTED
          }
        }
      }
      else {
        switch(error_code) {
        case 0x3e2:
switchD_14000886c_caseD_3e2:
          return "ERROR_EA_ACCESS_DENIED";  // ERROR_EA_ACCESS_DENIED
        case 0x3e3:
switchD_14000886c_caseD_3e3:
          return "ERROR_OPERATION_ABORTED";  // ERROR_OPERATION_ABORTED
        case 0x3e4:
switchD_14000886c_caseD_3e4:
          return "ERROR_IO_INCOMPLETE";  // ERROR_IO_INCOMPLETE
        case 0x3e5:
switchD_14000886c_caseD_3e5:
          return "ERROR_IO_PENDING";  // ERROR_IO_PENDING
        case 0x3e6:
switchD_14000886c_caseD_3e6:
          return "ERROR_NOACCESS";  // ERROR_NOACCESS
        case 999:
switchD_14000886c_caseD_3e7:
          return "ERROR_SWAPERROR";  // ERROR_SWAPERROR
        case 0x3e9:
switchD_14000886c_caseD_3e9:
          return "ERROR_STACK_OVERFLOW";  // ERROR_STACK_OVERFLOW
        case 0x3ea:
switchD_14000886c_caseD_3ea:
          return "ERROR_INVALID_MESSAGE";  // ERROR_INVALID_MESSAGE
        case 0x3eb:
switchD_14000886c_caseD_3eb:
          return "ERROR_CAN_NOT_COMPLETE";  // ERROR_CAN_NOT_COMPLETE
        case 0x3ec:
switchD_14000886c_caseD_3ec:
          return "ERROR_INVALID_FLAGS";  // ERROR_INVALID_FLAGS
        case 0x3ed:
switchD_14000886c_caseD_3ed:
          return "ERROR_UNRECOGNIZED_VOLUME";  // ERROR_UNRECOGNIZED_VOLUME
        case 0x3ee:
switchD_140003517_caseD_800703ee:
          return "ERROR_FILE_INVALID";  // ERROR_FILE_INVALID
        case 0x3ef:
switchD_140003517_caseD_800703ef:
          return "ERROR_FULLSCREEN_MODE";  // ERROR_FULLSCREEN_MODE
        case 0x3f0:
switchD_140003517_caseD_800703f0:
          return "ERROR_NO_TOKEN";  // ERROR_NO_TOKEN
        case 0x3f1:
switchD_140003517_caseD_800703f1:
          return "ERROR_BADDB";  // ERROR_BADDB
        case 0x3f2:
switchD_140003517_caseD_800703f2:
          return "ERROR_BADKEY";  // ERROR_BADKEY
        case 0x3f3:
switchD_140003517_caseD_800703f3:
          return "ERROR_CANTOPEN";  // ERROR_CANTOPEN
        case 0x3f4:
switchD_140003517_caseD_800703f4:
          return "ERROR_CANTREAD";  // ERROR_CANTREAD
        case 0x3f5:
switchD_140003517_caseD_800703f5:
          return "ERROR_CANTWRITE";  // ERROR_CANTWRITE
        case 0x3f6:
switchD_140003517_caseD_800703f6:
          return "ERROR_REGISTRY_RECOVERED";  // ERROR_REGISTRY_RECOVERED
        case 0x3f7:
switchD_140003517_caseD_800703f7:
          return "ERROR_REGISTRY_CORRUPT";  // ERROR_REGISTRY_CORRUPT
        }
      }
    }
    else {
      switch(error_code) {
      case 0x3f9:
switchD_140003517_caseD_800703f9:
        return "ERROR_NOT_REGISTRY_FILE";  // ERROR_NOT_REGISTRY_FILE
      case 0x3fa:
switchD_140003517_caseD_800703fa:
        return "ERROR_KEY_DELETED";  // ERROR_KEY_DELETED
      case 0x3fb:
switchD_140003517_caseD_800703fb:
        return "ERROR_NO_LOG_SPACE";  // ERROR_NO_LOG_SPACE
      case 0x3fc:
switchD_140003517_caseD_800703fc:
        return "ERROR_KEY_HAS_CHILDREN";  // ERROR_KEY_HAS_CHILDREN
      case 0x3fd:
switchD_140003517_caseD_800703fd:
        return "ERROR_CHILD_MUST_BE_VOLATILE";  // ERROR_CHILD_MUST_BE_VOLATILE
      case 0x3fe:
switchD_140003517_caseD_800703fe:
        return "ERROR_NOTIFY_ENUM_DIR";  // ERROR_NOTIFY_ENUM_DIR
      case 0x41b:
switchD_140003517_caseD_8007041b:
        return "ERROR_DEPENDENT_SERVICES_RUNNING";  // ERROR_DEPENDENT_SERVICES_RUNNING
      case 0x41c:
switchD_140003517_caseD_8007041c:
        return "ERROR_INVALID_SERVICE_CONTROL";  // ERROR_INVALID_SERVICE_CONTROL
      case 0x41d:
switchD_140003517_caseD_8007041d:
        return "ERROR_SERVICE_REQUEST_TIMEOUT";  // ERROR_SERVICE_REQUEST_TIMEOUT
      case 0x41e:
switchD_140003517_caseD_8007041e:
        return "ERROR_SERVICE_NO_THREAD";  // ERROR_SERVICE_NO_THREAD
      case 0x41f:
switchD_140003517_caseD_8007041f:
        return "ERROR_SERVICE_DATABASE_LOCKED";  // ERROR_SERVICE_DATABASE_LOCKED
      case 0x420:
switchD_140003517_caseD_80070420:
        return "ERROR_SERVICE_ALREADY_RUNNING";  // ERROR_SERVICE_ALREADY_RUNNING
      case 0x421:
switchD_140003517_caseD_80070421:
        return "ERROR_INVALID_SERVICE_ACCOUNT";  // ERROR_INVALID_SERVICE_ACCOUNT
      case 0x422:
switchD_140003517_caseD_80070422:
        return "ERROR_SERVICE_DISABLED";  // ERROR_SERVICE_DISABLED
      case 0x423:
switchD_140003517_caseD_80070423:
        return "ERROR_CIRCULAR_DEPENDENCY";  // ERROR_CIRCULAR_DEPENDENCY
      case 0x424:
switchD_140003517_caseD_80070424:
        return "ERROR_SERVICE_DOES_NOT_EXIST";  // ERROR_SERVICE_DOES_NOT_EXIST
      case 0x425:
switchD_140003517_caseD_80070425:
        return "ERROR_SERVICE_CANNOT_ACCEPT_CTRL";  // ERROR_SERVICE_CANNOT_ACCEPT_CTRL
      case 0x426:
switchD_140003517_caseD_80070426:
        return "ERROR_SERVICE_NOT_ACTIVE";  // ERROR_SERVICE_NOT_ACTIVE
      case 0x427:
switchD_140003517_caseD_80070427:
        return "ERROR_FAILED_SERVICE_CONTROLLER_CONNECT";  // ERROR_FAILED_SERVICE_CONTROLLER_CONNECT
      case 0x428:
switchD_140003517_caseD_80070428:
        return "ERROR_EXCEPTION_IN_SERVICE";  // ERROR_EXCEPTION_IN_SERVICE
      case 0x429:
switchD_140003517_caseD_80070429:
        return "ERROR_DATABASE_DOES_NOT_EXIST";  // ERROR_DATABASE_DOES_NOT_EXIST
      case 0x42a:
switchD_140008934_caseD_42a:
        return "ERROR_SERVICE_SPECIFIC_ERROR";  // ERROR_SERVICE_SPECIFIC_ERROR
      case 0x42b:
switchD_140003544_caseD_8007042b:
        return "ERROR_PROCESS_ABORTED";  // ERROR_PROCESS_ABORTED
      case 0x42c:
switchD_140003544_caseD_8007042c:
        return "ERROR_SERVICE_DEPENDENCY_FAIL";  // ERROR_SERVICE_DEPENDENCY_FAIL
      case 0x42d:
switchD_140003544_caseD_8007042d:
        return "ERROR_SERVICE_LOGON_FAILED";  // ERROR_SERVICE_LOGON_FAILED
      case 0x42e:
switchD_140003544_caseD_8007042e:
        return "ERROR_SERVICE_START_HANG";  // ERROR_SERVICE_START_HANG
      case 0x42f:
switchD_140003544_caseD_8007042f:
        return "ERROR_INVALID_SERVICE_LOCK";  // ERROR_INVALID_SERVICE_LOCK
      case 0x430:
switchD_140003544_caseD_80070430:
        return "ERROR_SERVICE_MARKED_FOR_DELETE";  // ERROR_SERVICE_MARKED_FOR_DELETE
      case 0x431:
switchD_140003544_caseD_80070431:
        return "ERROR_SERVICE_EXISTS";  // ERROR_SERVICE_EXISTS
      case 0x432:
switchD_140003544_caseD_80070432:
        return "ERROR_ALREADY_RUNNING_LKG";  // ERROR_ALREADY_RUNNING_LKG
      case 0x433:
switchD_140003544_caseD_80070433:
        return "ERROR_SERVICE_DEPENDENCY_DELETED";  // ERROR_SERVICE_DEPENDENCY_DELETED
      case 0x434:
switchD_140003544_caseD_80070434:
        return "ERROR_BOOT_ALREADY_ACCEPTED";  // ERROR_BOOT_ALREADY_ACCEPTED
      case 0x435:
switchD_140003544_caseD_80070435:
        return "ERROR_SERVICE_NEVER_STARTED";  // ERROR_SERVICE_NEVER_STARTED
      case 0x436:
switchD_140003544_caseD_80070436:
        return "ERROR_DUPLICATE_SERVICE_NAME";  // ERROR_DUPLICATE_SERVICE_NAME
      case 0x437:
switchD_140003544_caseD_80070437:
        return "ERROR_DIFFERENT_SERVICE_ACCOUNT";  // ERROR_DIFFERENT_SERVICE_ACCOUNT
      case 0x438:
switchD_140003544_caseD_80070438:
        return "ERROR_CANNOT_DETECT_DRIVER_FAILURE";  // ERROR_CANNOT_DETECT_DRIVER_FAILURE
      case 0x439:
switchD_140003544_caseD_80070439:
        return "ERROR_CANNOT_DETECT_PROCESS_ABORT";  // ERROR_CANNOT_DETECT_PROCESS_ABORT
      case 0x43a:
switchD_140003544_caseD_8007043a:
        return "ERROR_NO_RECOVERY_PROGRAM";  // ERROR_NO_RECOVERY_PROGRAM
      case 0x43b:
switchD_140003544_caseD_8007043b:
        return "ERROR_SERVICE_NOT_IN_EXE";  // ERROR_SERVICE_NOT_IN_EXE
      case 0x43c:
switchD_140003544_caseD_8007043c:
        return "ERROR_NOT_SAFEBOOT_SERVICE";  // ERROR_NOT_SAFEBOOT_SERVICE
      case 0x44c:
switchD_140003544_caseD_8007044c:
        return "ERROR_END_OF_MEDIA";  // ERROR_END_OF_MEDIA
      case 0x44d:
switchD_140003544_caseD_8007044d:
        return "ERROR_FILEMARK_DETECTED";  // ERROR_FILEMARK_DETECTED
      case 0x44e:
switchD_140003544_caseD_8007044e:
        return "ERROR_BEGINNING_OF_MEDIA";  // ERROR_BEGINNING_OF_MEDIA
      case 0x44f:
switchD_140003544_caseD_8007044f:
        return "ERROR_SETMARK_DETECTED";  // ERROR_SETMARK_DETECTED
      case 0x450:
switchD_140003544_caseD_80070450:
        return "ERROR_NO_DATA_DETECTED";  // ERROR_NO_DATA_DETECTED
      case 0x451:
switchD_140003544_caseD_80070451:
        return "ERROR_PARTITION_FAILURE";  // ERROR_PARTITION_FAILURE
      case 0x452:
switchD_140003544_caseD_80070452:
        return "ERROR_INVALID_BLOCK_LENGTH";  // ERROR_INVALID_BLOCK_LENGTH
      case 0x453:
switchD_140003544_caseD_80070453:
        return "ERROR_DEVICE_NOT_PARTITIONED";  // ERROR_DEVICE_NOT_PARTITIONED
      case 0x454:
switchD_140003544_caseD_80070454:
        return "ERROR_UNABLE_TO_LOCK_MEDIA";  // ERROR_UNABLE_TO_LOCK_MEDIA
      case 0x455:
switchD_140003544_caseD_80070455:
        return "ERROR_UNABLE_TO_UNLOAD_MEDIA";  // ERROR_UNABLE_TO_UNLOAD_MEDIA
      case 0x456:
switchD_140003544_caseD_80070456:
        return "ERROR_MEDIA_CHANGED";  // ERROR_MEDIA_CHANGED
      case 0x457:
switchD_140003544_caseD_80070457:
        return "ERROR_BUS_RESET";  // ERROR_BUS_RESET
      case 0x458:
switchD_140003544_caseD_80070458:
        return "ERROR_NO_MEDIA_IN_DRIVE";  // ERROR_NO_MEDIA_IN_DRIVE
      case 0x459:
switchD_140003544_caseD_80070459:
        return "ERROR_NO_UNICODE_TRANSLATION";  // ERROR_NO_UNICODE_TRANSLATION
      case 0x45a:
switchD_140003544_caseD_8007045a:
        return "ERROR_DLL_INIT_FAILED";  // ERROR_DLL_INIT_FAILED
      case 0x45b:
switchD_140003544_caseD_8007045b:
        return "ERROR_SHUTDOWN_IN_PROGRESS";  // ERROR_SHUTDOWN_IN_PROGRESS
      case 0x45c:
switchD_140003544_caseD_8007045c:
        return "ERROR_NO_SHUTDOWN_IN_PROGRESS";  // ERROR_NO_SHUTDOWN_IN_PROGRESS
      case 0x45d:
switchD_140003544_caseD_8007045d:
        return "ERROR_IO_DEVICE";  // ERROR_IO_DEVICE
      case 0x45e:
switchD_140003544_caseD_8007045e:
        return "ERROR_SERIAL_NO_DEVICE";  // ERROR_SERIAL_NO_DEVICE
      case 0x45f:
switchD_140003544_caseD_8007045f:
        return "ERROR_IRQ_BUSY";  // ERROR_IRQ_BUSY
      case 0x460:
switchD_140003544_caseD_80070460:
        return "ERROR_MORE_WRITES";  // ERROR_MORE_WRITES
      case 0x461:
switchD_140003544_caseD_80070461:
        return "ERROR_COUNTER_TIMEOUT";  // ERROR_COUNTER_TIMEOUT
      case 0x462:
switchD_140003544_caseD_80070462:
        return "ERROR_FLOPPY_ID_MARK_NOT_FOUND";  // ERROR_FLOPPY_ID_MARK_NOT_FOUND
      case 0x463:
switchD_140003544_caseD_80070463:
        return "ERROR_FLOPPY_WRONG_CYLINDER";  // ERROR_FLOPPY_WRONG_CYLINDER
      case 0x464:
switchD_140003544_caseD_80070464:
        return "ERROR_FLOPPY_UNKNOWN_ERROR";  // ERROR_FLOPPY_UNKNOWN_ERROR
      case 0x465:
switchD_140003544_caseD_80070465:
        return "ERROR_FLOPPY_BAD_REGISTERS";  // ERROR_FLOPPY_BAD_REGISTERS
      case 0x466:
switchD_140003544_caseD_80070466:
        return "ERROR_DISK_RECALIBRATE_FAILED";  // ERROR_DISK_RECALIBRATE_FAILED
      case 0x467:
switchD_140003544_caseD_80070467:
        return "ERROR_DISK_OPERATION_FAILED";  // ERROR_DISK_OPERATION_FAILED
      case 0x468:
switchD_140003544_caseD_80070468:
        return "ERROR_DISK_RESET_FAILED";  // ERROR_DISK_RESET_FAILED
      case 0x469:
switchD_140003544_caseD_80070469:
        return "ERROR_EOM_OVERFLOW";  // ERROR_EOM_OVERFLOW
      case 0x46a:
switchD_140003544_caseD_8007046a:
        return "ERROR_NOT_ENOUGH_SERVER_MEMORY";  // ERROR_NOT_ENOUGH_SERVER_MEMORY
      case 0x46b:
switchD_140003544_caseD_8007046b:
        return "ERROR_POSSIBLE_DEADLOCK";  // ERROR_POSSIBLE_DEADLOCK
      case 0x46c:
switchD_140003544_caseD_8007046c:
        return "ERROR_MAPPED_ALIGNMENT";  // ERROR_MAPPED_ALIGNMENT
      case 0x474:
switchD_140003544_caseD_80070474:
        return "ERROR_SET_POWER_STATE_VETOED";  // ERROR_SET_POWER_STATE_VETOED
      case 0x475:
switchD_140003544_caseD_80070475:
        return "ERROR_SET_POWER_STATE_FAILED";  // ERROR_SET_POWER_STATE_FAILED
      case 0x476:
switchD_140003544_caseD_80070476:
        return "ERROR_TOO_MANY_LINKS";  // ERROR_TOO_MANY_LINKS
      case 0x47e:
switchD_140003544_caseD_8007047e:
        return "ERROR_OLD_WIN_VERSION & DIERR_OLDDIRECTINPUTVERSION";  // ERROR_OLD_WIN_VERSION & DIERR_OLDDIRECTINPUTVERSION
      case 0x47f:
switchD_140003544_caseD_8007047f:
        return "ERROR_APP_WRONG_OS";  // ERROR_APP_WRONG_OS
      case 0x480:
switchD_140003544_caseD_80070480:
        return "ERROR_SINGLE_INSTANCE_APP";  // ERROR_SINGLE_INSTANCE_APP
      case 0x481:
switchD_140003544_caseD_80070481:
        return "ERROR_RMODE_APP & DIERR_BETADIRECTINPUTVERSION";  // ERROR_RMODE_APP & DIERR_BETADIRECTINPUTVERSION
      case 0x482:
switchD_140003544_caseD_80070482:
        return "ERROR_INVALID_DLL";  // ERROR_INVALID_DLL
      case 0x483:
switchD_140003544_caseD_80070483:
        return "ERROR_NO_ASSOCIATION";  // ERROR_NO_ASSOCIATION
      case 0x484:
switchD_140003544_caseD_80070484:
        return "ERROR_DDE_FAIL";  // ERROR_DDE_FAIL
      case 0x485:
switchD_140003544_caseD_80070485:
        return "ERROR_DLL_NOT_FOUND";  // ERROR_DLL_NOT_FOUND
      case 0x486:
switchD_140003544_caseD_80070486:
        return "ERROR_NO_MORE_USER_HANDLES";  // ERROR_NO_MORE_USER_HANDLES
      case 0x487:
switchD_140003544_caseD_80070487:
        return "ERROR_MESSAGE_SYNC_ONLY";  // ERROR_MESSAGE_SYNC_ONLY
      case 0x488:
switchD_140003544_caseD_80070488:
        return "ERROR_SOURCE_ELEMENT_EMPTY";  // ERROR_SOURCE_ELEMENT_EMPTY
      case 0x489:
switchD_140003544_caseD_80070489:
        return "ERROR_DESTINATION_ELEMENT_FULL";  // ERROR_DESTINATION_ELEMENT_FULL
      case 0x48a:
        goto switchD_140008934_caseD_48a;
      case 0x48b:
        goto switchD_14000356c_caseD_8007048b;
      case 0x48c:
        goto switchD_14000356c_caseD_8007048c;
      case 0x48d:
        goto switchD_14000356c_caseD_8007048d;
      case 0x48e:
        goto switchD_14000356c_caseD_8007048e;
      case 0x48f:
        goto switchD_14000356c_caseD_8007048f;
      case 0x490:
        goto switchD_14000356c_caseD_80070490;
      case 0x491:
        goto switchD_14000356c_caseD_80070491;
      case 0x492:
        goto switchD_14000356c_caseD_80070492;
      case 0x493:
        goto switchD_14000356c_caseD_80070493;
      case 0x494:
        goto switchD_14000356c_caseD_80070494;
      case 0x495:
        goto switchD_14000356c_caseD_80070495;
      case 0x497:
        goto switchD_14000356c_caseD_80070497;
      case 0x498:
        goto switchD_14000356c_caseD_80070498;
      case 0x499:
        goto switchD_14000356c_caseD_80070499;
      case 0x49a:
        goto switchD_14000356c_caseD_8007049a;
      case 0x49b:
        goto switchD_14000356c_caseD_8007049b;
      case 0x49c:
        goto switchD_14000356c_caseD_8007049c;
      case 0x49d:
        goto switchD_14000356c_caseD_8007049d;
      case 0x4b0:
        goto switchD_14000356c_caseD_800704b0;
      case 0x4b1:
        goto switchD_14000356c_caseD_800704b1;
      case 0x4b2:
        goto switchD_14000356c_caseD_800704b2;
      case 0x4b3:
        goto switchD_14000356c_caseD_800704b3;
      case 0x4b4:
        goto switchD_14000356c_caseD_800704b4;
      case 0x4b5:
        goto switchD_14000356c_caseD_800704b5;
      case 0x4b6:
        goto switchD_14000356c_caseD_800704b6;
      case 0x4b7:
        goto switchD_14000356c_caseD_800704b7;
      case 0x4b8:
        goto switchD_14000356c_caseD_800704b8;
      case 0x4b9:
        goto switchD_14000356c_caseD_800704b9;
      case 0x4ba:
        goto switchD_14000356c_caseD_800704ba;
      case 0x4bb:
        goto switchD_14000356c_caseD_800704bb;
      case 0x4bc:
        goto switchD_14000356c_caseD_800704bc;
      case 0x4bd:
        goto switchD_14000356c_caseD_800704bd;
      case 0x4be:
        goto switchD_14000356c_caseD_800704be;
      case 0x4bf:
        goto switchD_14000356c_caseD_800704bf;
      case 0x4c0:
        goto switchD_14000356c_caseD_800704c0;
      case 0x4c1:
        goto switchD_14000356c_caseD_800704c1;
      case 0x4c2:
        goto switchD_14000356c_caseD_800704c2;
      case 0x4c3:
        goto switchD_14000356c_caseD_800704c3;
      case 0x4c4:
        goto switchD_14000356c_caseD_800704c4;
      case 0x4c5:
        goto switchD_14000356c_caseD_800704c5;
      case 0x4c6:
        goto switchD_14000356c_caseD_800704c6;
      case 0x4c7:
        goto switchD_14000356c_caseD_800704c7;
      case 0x4c8:
        goto switchD_14000356c_caseD_800704c8;
      case 0x4c9:
        goto switchD_14000356c_caseD_800704c9;
      case 0x4ca:
        goto switchD_14000356c_caseD_800704ca;
      case 0x4cb:
        goto switchD_14000356c_caseD_800704cb;
      case 0x4cc:
        goto switchD_14000356c_caseD_800704cc;
      case 0x4cd:
        goto switchD_14000356c_caseD_800704cd;
      case 0x4ce:
        goto switchD_14000356c_caseD_800704ce;
      case 0x4cf:
        goto switchD_14000356c_caseD_800704cf;
      case 0x4d0:
        goto switchD_14000356c_caseD_800704d0;
      case 0x4d1:
        goto switchD_14000356c_caseD_800704d1;
      case 0x4d2:
        goto switchD_14000356c_caseD_800704d2;
      case 0x4d3:
        goto switchD_14000356c_caseD_800704d3;
      case 0x4d4:
        goto switchD_14000356c_caseD_800704d4;
      case 0x4d5:
        goto switchD_14000356c_caseD_800704d5;
      case 0x4d6:
        goto switchD_14000356c_caseD_800704d6;
      case 0x4d7:
        goto switchD_14000356c_caseD_800704d7;
      case 0x4d8:
        goto switchD_14000356c_caseD_800704d8;
      case 0x4d9:
        goto switchD_14000356c_caseD_800704d9;
      case 0x4da:
        goto switchD_14000356c_caseD_800704da;
      case 0x4db:
        goto switchD_14000356c_caseD_800704db;
      case 0x4dc:
        goto switchD_14000356c_caseD_800704dc;
      case 0x4dd:
        goto switchD_14000356c_caseD_800704dd;
      case 0x4de:
        goto switchD_14000356c_caseD_800704de;
      case 0x4df:
        goto switchD_14000356c_caseD_800704df;
      case 0x4e0:
        goto switchD_14000356c_caseD_800704e0;
      case 0x4e1:
        goto switchD_14000356c_caseD_800704e1;
      case 0x4e2:
        goto switchD_14000356c_caseD_800704e2;
      case 0x4e3:
        goto switchD_14000356c_caseD_800704e3;
      case 0x4e4:
        goto switchD_14000356c_caseD_800704e4;
      case 0x4e5:
        goto switchD_14000356c_caseD_800704e5;
      case 0x4e6:
        goto switchD_14000356c_caseD_800704e6;
      case 0x4e7:
        goto switchD_14000356c_caseD_800704e7;
      case 0x4e8:
        goto switchD_14000356c_caseD_800704e8;
      case 0x4e9:
        goto switchD_14000356c_caseD_800704e9;
      case 0x4ea:
        goto switchD_14000356c_caseD_800704ea;
      case 0x4eb:
        goto switchD_14000356c_caseD_800704eb;
      case 0x4ec:
        goto switchD_14000356c_caseD_800704ec;
      case 0x4ed:
        goto switchD_14000356c_caseD_800704ed;
      case 0x4ee:
        goto switchD_14000356c_caseD_800704ee;
      case 0x4ef:
        goto switchD_14000356c_caseD_800704ef;
      case 0x4f0:
        goto switchD_14000356c_caseD_800704f0;
      case 0x4f1:
        goto switchD_14000356c_caseD_800704f1;
      case 0x4f7:
        goto switchD_14000356c_caseD_800704f7;
      case 0x4f9:
        goto switchD_14000356c_caseD_800704f9;
      case 0x4fa:
        goto switchD_14000356c_caseD_800704fa;
      case 0x4fb:
        goto switchD_14000356c_caseD_800704fb;
      case 0x4fc:
        goto switchD_14000356c_caseD_800704fc;
      case 0x514:
        goto switchD_14000356c_caseD_80070514;
      case 0x515:
        goto switchD_14000356c_caseD_80070515;
      case 0x516:
        goto switchD_14000356c_caseD_80070516;
      case 0x517:
        goto switchD_14000356c_caseD_80070517;
      case 0x518:
        goto switchD_14000356c_caseD_80070518;
      case 0x519:
        goto switchD_14000356c_caseD_80070519;
      case 0x51a:
        goto switchD_14000356c_caseD_8007051a;
      case 0x51b:
        goto switchD_14000356c_caseD_8007051b;
      case 0x51c:
        goto switchD_14000356c_caseD_8007051c;
      case 0x51d:
        goto switchD_14000356c_caseD_8007051d;
      case 0x51e:
        goto switchD_14000356c_caseD_8007051e;
      case 0x51f:
        goto switchD_14000356c_caseD_8007051f;
      case 0x520:
        goto switchD_14000356c_caseD_80070520;
      case 0x521:
        goto switchD_14000356c_caseD_80070521;
      case 0x522:
        goto switchD_14000356c_caseD_80070522;
      case 0x523:
        goto switchD_14000356c_caseD_80070523;
      case 0x524:
        goto switchD_14000356c_caseD_80070524;
      case 0x525:
        goto switchD_14000356c_caseD_80070525;
      case 0x526:
        goto switchD_14000356c_caseD_80070526;
      case 0x527:
        goto switchD_14000356c_caseD_80070527;
      case 0x528:
        goto switchD_14000356c_caseD_80070528;
      case 0x529:
        goto switchD_14000356c_caseD_80070529;
      case 0x52a:
        goto switchD_14000356c_caseD_8007052a;
      case 0x52b:
        goto switchD_14000356c_caseD_8007052b;
      case 0x52c:
        goto switchD_14000356c_caseD_8007052c;
      case 0x52d:
        goto switchD_14000356c_caseD_8007052d;
      case 0x52e:
        goto switchD_14000356c_caseD_8007052e;
      case 0x52f:
        goto switchD_14000356c_caseD_8007052f;
      case 0x530:
        goto switchD_14000356c_caseD_80070530;
      case 0x531:
        goto switchD_14000356c_caseD_80070531;
      case 0x532:
        goto switchD_14000356c_caseD_80070532;
      case 0x533:
        goto switchD_14000356c_caseD_80070533;
      case 0x534:
        goto switchD_14000356c_caseD_80070534;
      case 0x535:
        goto switchD_14000356c_caseD_80070535;
      case 0x536:
        goto switchD_14000356c_caseD_80070536;
      case 0x537:
        goto switchD_14000356c_caseD_80070537;
      case 0x538:
        goto switchD_14000356c_caseD_80070538;
      case 0x539:
        goto switchD_14000356c_caseD_80070539;
      case 0x53a:
        goto switchD_14000356c_caseD_8007053a;
      case 0x53c:
        goto switchD_14000356c_caseD_8007053c;
      case 0x53d:
        goto switchD_14000356c_caseD_8007053d;
      case 0x53e:
        goto switchD_14000356c_caseD_8007053e;
      case 0x53f:
        goto switchD_14000356c_caseD_8007053f;
      case 0x540:
        goto switchD_14000356c_caseD_80070540;
      case 0x541:
        goto switchD_14000356c_caseD_80070541;
      case 0x542:
        goto switchD_14000356c_caseD_80070542;
      case 0x543:
        goto switchD_14000356c_caseD_80070543;
      case 0x544:
        goto switchD_14000356c_caseD_80070544;
      case 0x545:
        goto switchD_14000356c_caseD_80070545;
      case 0x546:
        goto switchD_14000356c_caseD_80070546;
      case 0x547:
        goto switchD_14000356c_caseD_80070547;
      case 0x548:
        goto switchD_14000356c_caseD_80070548;
      case 0x549:
        goto switchD_14000356c_caseD_80070549;
      case 0x54a:
        goto switchD_14000356c_caseD_8007054a;
      case 0x54b:
        goto switchD_14000356c_caseD_8007054b;
      case 0x54c:
        goto switchD_14000356c_caseD_8007054c;
      case 0x54d:
        goto switchD_14000356c_caseD_8007054d;
      case 0x54e:
        goto switchD_14000356c_caseD_8007054e;
      case 0x54f:
        goto switchD_14000356c_caseD_8007054f;
      case 0x550:
        goto switchD_14000356c_caseD_80070550;
      case 0x551:
        goto switchD_14000356c_caseD_80070551;
      case 0x552:
        goto switchD_14000356c_caseD_80070552;
      case 0x553:
        goto switchD_14000356c_caseD_80070553;
      case 0x554:
        goto switchD_14000356c_caseD_80070554;
      case 0x555:
        goto switchD_14000356c_caseD_80070555;
      case 0x556:
        goto switchD_14000356c_caseD_80070556;
      case 0x557:
        goto switchD_14000356c_caseD_80070557;
      case 0x558:
        goto switchD_14000356c_caseD_80070558;
      case 0x559:
        goto switchD_14000356c_caseD_80070559;
      case 0x55a:
        goto switchD_14000356c_caseD_8007055a;
      case 0x55b:
        goto switchD_14000356c_caseD_8007055b;
      case 0x55c:
        goto switchD_14000356c_caseD_8007055c;
      case 0x55d:
        goto switchD_14000356c_caseD_8007055d;
      case 0x55e:
        goto switchD_14000356c_caseD_8007055e;
      case 0x55f:
        goto switchD_14000356c_caseD_8007055f;
      case 0x560:
        goto switchD_14000356c_caseD_80070560;
      case 0x561:
        goto switchD_14000356c_caseD_80070561;
      case 0x562:
        goto switchD_14000356c_caseD_80070562;
      case 0x563:
        goto switchD_14000356c_caseD_80070563;
      case 0x564:
        goto switchD_14000356c_caseD_80070564;
      case 0x565:
        goto switchD_14000356c_caseD_80070565;
      case 0x566:
        goto switchD_14000356c_caseD_80070566;
      case 0x567:
        goto switchD_14000356c_caseD_80070567;
      case 0x568:
        goto switchD_14000356c_caseD_80070568;
      case 0x569:
        goto switchD_14000356c_caseD_80070569;
      case 0x56a:
        goto switchD_14000356c_caseD_8007056a;
      case 0x56b:
        goto switchD_14000356c_caseD_8007056b;
      case 0x56c:
        goto switchD_14000356c_caseD_8007056c;
      case 0x56d:
        goto switchD_14000356c_caseD_8007056d;
      case 0x56e:
        goto switchD_14000356c_caseD_8007056e;
      case 0x56f:
        goto switchD_14000356c_caseD_8007056f;
      case 0x570:
        goto switchD_14000356c_caseD_80070570;
      case 0x571:
        goto switchD_14000356c_caseD_80070571;
      case 0x572:
        goto switchD_14000356c_caseD_80070572;
      case 0x573:
        goto switchD_14000356c_caseD_80070573;
      case 0x574:
        goto switchD_14000356c_caseD_80070574;
      case 0x575:
        goto switchD_14000356c_caseD_80070575;
      case 0x576:
        goto switchD_14000356c_caseD_80070576;
      case 0x577:
        goto switchD_14000356c_caseD_80070577;
      case 0x578:
        goto switchD_14000356c_caseD_80070578;
      case 0x579:
        goto switchD_14000356c_caseD_80070579;
      case 0x57a:
        goto switchD_14000356c_caseD_8007057a;
      case 0x57b:
        goto switchD_14000356c_caseD_8007057b;
      case 0x57c:
        goto switchD_14000356c_caseD_8007057c;
      case 0x57d:
        goto switchD_14000356c_caseD_8007057d;
      case 0x57e:
        goto switchD_14000356c_caseD_8007057e;
      case 0x57f:
        goto switchD_14000356c_caseD_8007057f;
      case 0x580:
        goto switchD_14000356c_caseD_80070580;
      case 0x581:
        goto switchD_14000356c_caseD_80070581;
      case 0x582:
        goto switchD_14000356c_caseD_80070582;
      case 0x583:
        goto switchD_14000356c_caseD_80070583;
      case 0x584:
        goto switchD_14000356c_caseD_80070584;
      case 0x585:
        goto switchD_14000356c_caseD_80070585;
      case 0x586:
        goto switchD_14000356c_caseD_80070586;
      case 0x587:
        goto switchD_14000356c_caseD_80070587;
      case 0x588:
        goto switchD_14000356c_caseD_80070588;
      case 0x589:
        goto switchD_14000356c_caseD_80070589;
      case 0x58a:
        goto switchD_14000356c_caseD_8007058a;
      case 0x58b:
        goto switchD_14000356c_caseD_8007058b;
      case 0x58c:
        goto switchD_14000356c_caseD_8007058c;
      case 0x58d:
        goto switchD_14000356c_caseD_8007058d;
      case 0x58e:
        goto switchD_14000356c_caseD_8007058e;
      case 0x58f:
        goto switchD_14000356c_caseD_8007058f;
      case 0x590:
        goto switchD_14000356c_caseD_80070590;
      case 0x591:
        goto switchD_14000356c_caseD_80070591;
      case 0x592:
        goto switchD_14000356c_caseD_80070592;
      case 0x593:
        goto switchD_14000356c_caseD_80070593;
      case 0x594:
        goto switchD_14000356c_caseD_80070594;
      case 0x595:
        goto switchD_14000356c_caseD_80070595;
      case 0x596:
        goto switchD_14000356c_caseD_80070596;
      case 0x597:
        goto switchD_14000356c_caseD_80070597;
      case 0x598:
        goto switchD_14000356c_caseD_80070598;
      case 0x599:
        goto switchD_14000356c_caseD_80070599;
      case 0x59a:
        goto switchD_14000356c_caseD_8007059a;
      case 0x59b:
        goto switchD_14000356c_caseD_8007059b;
      case 0x59c:
        goto switchD_14000356c_caseD_8007059c;
      case 0x59d:
        goto switchD_14000356c_caseD_8007059d;
      case 0x59e:
        goto switchD_14000356c_caseD_8007059e;
      case 0x59f:
        goto switchD_14000356c_caseD_8007059f;
      case 0x5a0:
        goto switchD_14000356c_caseD_800705a0;
      case 0x5a1:
        goto switchD_14000356c_caseD_800705a1;
      case 0x5a2:
        goto switchD_14000356c_caseD_800705a2;
      case 0x5a3:
        goto switchD_14000356c_caseD_800705a3;
      case 0x5a4:
        goto switchD_14000356c_caseD_800705a4;
      case 0x5a5:
        goto switchD_14000356c_caseD_800705a5;
      case 0x5a6:
        goto switchD_14000356c_caseD_800705a6;
      case 0x5a7:
        goto switchD_14000356c_caseD_800705a7;
      case 0x5a8:
        goto switchD_14000356c_caseD_800705a8;
      case 0x5a9:
        goto switchD_14000356c_caseD_800705a9;
      case 0x5aa:
        goto switchD_14000356c_caseD_800705aa;
      case 0x5ab:
        goto switchD_14000356c_caseD_800705ab;
      case 0x5ac:
        goto switchD_14000356c_caseD_800705ac;
      case 0x5ad:
        goto switchD_14000356c_caseD_800705ad;
      case 0x5ae:
        goto switchD_14000356c_caseD_800705ae;
      case 0x5af:
        goto switchD_14000356c_caseD_800705af;
      case 0x5b0:
        goto switchD_14000356c_caseD_800705b0;
      case 0x5b1:
        goto switchD_14000356c_caseD_800705b1;
      case 0x5b2:
        goto switchD_14000356c_caseD_800705b2;
      case 0x5b3:
        goto switchD_14000356c_caseD_800705b3;
      case 0x5b4:
        goto switchD_14000356c_caseD_800705b4;
      case 0x5b5:
        goto switchD_14000356c_caseD_800705b5;
      }
    }
  }
  else if (error_code < 0x20e7) {
    if (error_code == 0x20e6) {
switchD_140003e45_caseD_800720e6:
      return "ERROR_DS_CANT_RETRIEVE_CHILD";  // ERROR_DS_CANT_RETRIEVE_CHILD
    }
    if (error_code < 0x139a) {
      if (error_code == 0x1399) {
switchD_140003a5e_caseD_80071399:
        return "ERROR_RESMON_CREATE_FAILED";  // ERROR_RESMON_CREATE_FAILED
      }
      if (error_code < 0x724) {
        if (error_code == 0x723) goto switchD_1400035ab_caseD_5a;
        if (error_code < 0x6ce) {
          if (error_code == 0x6cd) goto switchD_1400035ab_caseD_5;
          if (error_code < 0x669) {
            if (error_code == 0x668) goto switchD_14000356c_caseD_80070668;
            if (error_code < 0x654) {
              if (error_code == 0x653) goto switchD_14000356c_caseD_80070653;
              if (error_code < 0x649) {
                if (error_code == 0x648) goto switchD_14000356c_caseD_80070648;
                if (error_code < 0x644) {
                  if (error_code == 0x643) goto switchD_14000356c_caseD_80070643;
                  if (error_code == 0x5dd) goto switchD_14000356c_caseD_800705dd;
                  if (error_code == 0x5de) goto switchD_14000356c_caseD_800705de;
                  if (error_code == 0x5df) goto switchD_14000356c_caseD_800705df;
                  if (error_code == 0x641) goto switchD_14000356c_caseD_80070641;
                  if (error_code == 0x642) goto switchD_14000356c_caseD_80070642;
                }
                else {
                  if (error_code == 0x644) goto switchD_14000356c_caseD_80070644;
                  if (error_code == 0x645) goto switchD_14000356c_caseD_80070645;
                  if (error_code == 0x646) goto switchD_14000356c_caseD_80070646;
                  if (error_code == 0x647) goto switchD_14000356c_caseD_80070647;
                }
              }
              else if (error_code < 0x64f) {
                if (error_code == 0x64e) goto switchD_14000356c_caseD_8007064e;
                if (error_code == 0x649) goto switchD_14000356c_caseD_80070649;
                if (error_code == 0x64a) goto switchD_14000356c_caseD_8007064a;
                if (error_code == 0x64b) goto switchD_14000356c_caseD_8007064b;
                if (error_code == 0x64c) goto switchD_14000356c_caseD_8007064c;
                if (error_code == 0x64d) goto switchD_14000356c_caseD_8007064d;
              }
              else {
                if (error_code == 0x64f) goto switchD_14000356c_caseD_8007064f;
                if (error_code == 0x650) goto switchD_14000356c_caseD_80070650;
                if (error_code == 0x651) goto switchD_14000356c_caseD_80070651;
                if (error_code == 0x652) goto switchD_14000356c_caseD_80070652;
              }
            }
            else {
              switch(error_code) {
              case 0x654:
                goto switchD_14000356c_caseD_80070654;
              case 0x655:
                goto switchD_14000356c_caseD_80070655;
              case 0x656:
                goto switchD_14000356c_caseD_80070656;
              case 0x657:
                goto switchD_14000356c_caseD_80070657;
              case 0x658:
                goto switchD_14000356c_caseD_80070658;
              case 0x659:
                goto switchD_14000356c_caseD_80070659;
              case 0x65a:
                goto switchD_14000356c_caseD_8007065a;
              case 0x65b:
                goto switchD_14000356c_caseD_8007065b;
              case 0x65c:
                goto switchD_14000356c_caseD_8007065c;
              case 0x65d:
                goto switchD_14000356c_caseD_8007065d;
              case 0x65e:
                goto switchD_14000356c_caseD_8007065e;
              case 0x65f:
                goto switchD_14000356c_caseD_8007065f;
              case 0x660:
                goto switchD_14000356c_caseD_80070660;
              case 0x661:
                goto switchD_14000356c_caseD_80070661;
              case 0x662:
                goto switchD_14000356c_caseD_80070662;
              case 0x663:
                goto switchD_14000356c_caseD_80070663;
              case 0x664:
                goto switchD_14000356c_caseD_80070664;
              case 0x665:
                goto switchD_14000356c_caseD_80070665;
              case 0x666:
                goto switchD_14000356c_caseD_80070666;
              case 0x667:
                goto switchD_14000356c_caseD_80070667;
              }
            }
          }
          else if (error_code < 0x6b6) {
            if (error_code == 0x6b5) goto switchD_14000356c_caseD_800706b5;
            if (error_code < 0x6ab) {
              if (error_code == 0x6aa) goto switchD_14000356c_caseD_800706aa;
              if (error_code < 0x6a6) {
                if (error_code == 0x6a5) goto switchD_14000356c_caseD_800706a5;
                if (error_code == 0x669) goto switchD_14000356c_caseD_80070669;
                if (error_code == 0x66a) goto switchD_14000356c_caseD_8007066a;
                if (error_code == 0x66b) goto switchD_14000356c_caseD_8007066b;
                if (error_code == 0x66c) goto switchD_14000356c_caseD_8007066c;
                if (error_code == 0x6a4) goto switchD_14000356c_caseD_800706a4;
              }
              else {
                if (error_code == 0x6a6) goto switchD_14000356c_caseD_800706a6;
                if (error_code == 0x6a7) goto switchD_14000356c_caseD_800706a7;
                if (error_code == 0x6a8) goto switchD_14000356c_caseD_800706a8;
                if (error_code == 0x6a9) goto switchD_14000356c_caseD_800706a9;
              }
            }
            else if (error_code < 0x6b1) {
              if (error_code == 0x6b0) goto switchD_14000356c_caseD_800706b0;
              if (error_code == 0x6ab) goto switchD_14000356c_caseD_800706ab;
              if (error_code == 0x6ac) goto switchD_14000356c_caseD_800706ac;
              if (error_code == 0x6ad) goto switchD_14000356c_caseD_800706ad;
              if (error_code == 0x6ae) goto switchD_14000356c_caseD_800706ae;
              if (error_code == 0x6af) goto switchD_14000356c_caseD_800706af;
            }
            else {
              if (error_code == 0x6b1) goto switchD_14000356c_caseD_800706b1;
              if (error_code == 0x6b2) goto switchD_14000356c_caseD_800706b2;
              if (error_code == 0x6b3) goto switchD_14000356c_caseD_800706b3;
              if (error_code == 0x6b4) goto switchD_14000356c_caseD_800706b4;
            }
          }
          else {
            switch(error_code) {
            case 0x6b6:
              goto switchD_14000356c_caseD_800706b6;
            case 0x6b7:
              goto switchD_14000356c_caseD_800706b7;
            case 0x6b8:
              goto switchD_14000356c_caseD_800706b8;
            case 0x6b9:
              goto switchD_14000356c_caseD_800706b9;
            case 0x6ba:
              goto switchD_14000356c_caseD_800706ba;
            case 0x6bb:
              goto switchD_14000356c_caseD_800706bb;
            case 0x6bc:
              goto switchD_14000356c_caseD_800706bc;
            case 0x6bd:
              goto switchD_14000356c_caseD_800706bd;
            case 0x6be:
              goto switchD_14000356c_caseD_800706be;
            case 0x6bf:
              goto switchD_14000356c_caseD_800706bf;
            case 0x6c0:
              goto switchD_14000356c_caseD_800706c0;
            case 0x6c2:
              goto switchD_14000356c_caseD_800706c2;
            case 0x6c4:
              goto switchD_14000356c_caseD_800706c4;
            case 0x6c5:
              goto switchD_14000356c_caseD_800706c5;
            case 0x6c6:
              goto switchD_1400097e9_caseD_6c6;
            case 0x6c7:
              goto switchD_1400035ab_caseD_0;
            case 0x6c8:
              goto switchD_1400035ab_caseD_1;
            case 0x6c9:
              goto switchD_1400035ab_caseD_2;
            case 0x6cb:
              goto switchD_1400035ab_caseD_3;
            case 0x6cc:
              goto switchD_1400035ab_caseD_4;
            }
          }
        }
        else {
          switch(error_code) {
          case 0x6ce:
            goto switchD_1400035ab_caseD_6;
          case 0x6cf:
            goto switchD_1400035ab_caseD_7;
          case 0x6d0:
            goto switchD_1400035ab_caseD_8;
          case 0x6d1:
            goto switchD_1400035ab_caseD_9;
          case 0x6d2:
            goto switchD_1400035ab_caseD_a;
          case 0x6d3:
            goto switchD_1400035ab_caseD_b;
          case 0x6d4:
            goto switchD_1400035ab_caseD_c;
          case 0x6d5:
            goto switchD_1400035ab_caseD_d;
          case 0x6d6:
            goto switchD_1400035ab_caseD_e;
          case 0x6d7:
            goto switchD_1400035ab_caseD_f;
          case 0x6d8:
            goto switchD_1400035ab_caseD_10;
          case 0x6d9:
            goto switchD_1400035ab_caseD_11;
          case 0x6da:
            goto switchD_1400035ab_caseD_12;
          case 0x6db:
            goto switchD_1400035ab_caseD_13;
          case 0x6dc:
            goto switchD_1400035ab_caseD_14;
          case 0x6dd:
            goto switchD_1400035ab_caseD_15;
          case 0x6de:
            goto switchD_1400035ab_caseD_16;
          case 0x6df:
            goto switchD_1400035ab_caseD_17;
          case 0x6e0:
            goto switchD_1400035ab_caseD_18;
          case 0x6e1:
            goto switchD_1400035ab_caseD_19;
          case 0x6e2:
            goto switchD_1400035ab_caseD_1a;
          case 0x6e3:
            goto switchD_1400035ab_caseD_1b;
          case 0x6e4:
            goto switchD_1400035ab_caseD_1c;
          case 0x6e5:
            goto switchD_1400035ab_caseD_1d;
          case 0x6e6:
            goto switchD_1400035ab_caseD_1e;
          case 0x6e7:
            goto switchD_1400035ab_caseD_1f;
          case 0x6e8:
            goto switchD_1400035ab_caseD_20;
          case 0x6e9:
            goto switchD_1400035ab_caseD_21;
          case 0x6ea:
            goto switchD_1400035ab_caseD_22;
          case 0x6eb:
            goto switchD_1400035ab_caseD_23;
          case 0x6ec:
            goto switchD_1400035ab_caseD_24;
          case 0x6ed:
            goto switchD_1400035ab_caseD_25;
          case 0x6ee:
            goto switchD_1400035ab_caseD_26;
          case 0x6ef:
            goto switchD_1400035ab_caseD_27;
          case 0x6f1:
            goto switchD_1400035ab_caseD_28;
          case 0x6f2:
            goto switchD_1400035ab_caseD_29;
          case 0x6f3:
            goto switchD_1400035ab_caseD_2a;
          case 0x6f4:
            goto switchD_1400035ab_caseD_2b;
          case 0x6f5:
            goto switchD_1400035ab_caseD_2c;
          case 0x6f6:
            goto switchD_1400035ab_caseD_2d;
          case 0x6f7:
            goto switchD_1400035ab_caseD_2e;
          case 0x6f8:
            goto switchD_1400035ab_caseD_2f;
          case 0x6f9:
            goto switchD_1400035ab_caseD_30;
          case 0x6fa:
            goto switchD_1400035ab_caseD_31;
          case 0x6fb:
            goto switchD_1400035ab_caseD_32;
          case 0x6fc:
            goto switchD_1400035ab_caseD_33;
          case 0x6fd:
            goto switchD_1400035ab_caseD_34;
          case 0x6fe:
            goto switchD_1400035ab_caseD_35;
          case 0x6ff:
            goto switchD_1400035ab_caseD_36;
          case 0x700:
            goto switchD_1400035ab_caseD_37;
          case 0x701:
            goto switchD_1400035ab_caseD_38;
          case 0x702:
            goto switchD_1400035ab_caseD_39;
          case 0x703:
            goto switchD_1400035ab_caseD_3a;
          case 0x704:
            goto switchD_1400035ab_caseD_3b;
          case 0x705:
            goto switchD_1400035ab_caseD_3c;
          case 0x706:
            goto switchD_1400035ab_caseD_3d;
          case 0x707:
            goto switchD_1400035ab_caseD_3e;
          case 0x708:
            goto switchD_1400035ab_caseD_3f;
          case 0x709:
            goto switchD_1400035ab_caseD_40;
          case 0x70a:
            goto switchD_1400035ab_caseD_41;
          case 0x70b:
            goto switchD_1400035ab_caseD_42;
          case 0x70c:
            goto switchD_1400035ab_caseD_43;
          case 0x70d:
            goto switchD_1400035ab_caseD_44;
          case 0x70e:
            goto switchD_1400035ab_caseD_45;
          case 0x70f:
            goto switchD_1400035ab_caseD_46;
          case 0x710:
            goto switchD_1400035ab_caseD_47;
          case 0x711:
            goto switchD_1400035ab_caseD_48;
          case 0x712:
            goto switchD_1400035ab_caseD_49;
          case 0x713:
            goto switchD_1400035ab_caseD_4a;
          case 0x714:
            goto switchD_1400035ab_caseD_4b;
          case 0x715:
            goto switchD_1400035ab_caseD_4c;
          case 0x716:
            goto switchD_1400035ab_caseD_4d;
          case 0x717:
            goto switchD_1400035ab_caseD_4e;
          case 0x718:
            goto switchD_1400035ab_caseD_4f;
          case 0x719:
            goto switchD_1400035ab_caseD_50;
          case 0x71a:
            goto switchD_1400035ab_caseD_51;
          case 0x71b:
            goto switchD_1400035ab_caseD_52;
          case 0x71c:
            goto switchD_1400035ab_caseD_53;
          case 0x71d:
            goto switchD_1400035ab_caseD_54;
          case 0x71e:
            goto switchD_1400035ab_caseD_55;
          case 0x71f:
            goto switchD_1400035ab_caseD_56;
          case 0x720:
            goto switchD_1400035ab_caseD_57;
          case 0x721:
            goto switchD_1400035ab_caseD_58;
          case 0x722:
            goto switchD_1400035ab_caseD_59;
          }
        }
      }
      else if (error_code < 0xfa5) {
        if (error_code == 0xfa4) {
LAB_14000a04f:
          return "ERROR_FULL_BACKUP";  // ERROR_FULL_BACKUP
        }
        if (error_code < 0x7d4) {
          if (error_code == 0x7d3) goto switchD_1400035ab_caseD_85;
          if (error_code < 0x77b) {
            if (error_code == 0x77a) goto switchD_1400035ab_caseD_70;
            if (error_code < 0x770) {
              if (error_code == 0x76f) goto switchD_1400035ab_caseD_65;
              if (error_code < 0x76b) {
                if (error_code == 0x76a) goto switchD_1400035ab_caseD_60;
                if (error_code == 0x724) goto switchD_1400035ab_caseD_5b;
                if (error_code == 0x725) goto switchD_1400035ab_caseD_5c;
                if (error_code == 0x726) goto switchD_1400035ab_caseD_5d;
                if (error_code == 0x727) goto switchD_1400035ab_caseD_5e;
                if (error_code == 0x728) goto switchD_1400035ab_caseD_5f;
              }
              else {
                if (error_code == 0x76b) goto switchD_1400035ab_caseD_61;
                if (error_code == 0x76c) goto switchD_1400035ab_caseD_62;
                if (error_code == 0x76d) goto switchD_1400035ab_caseD_63;
                if (error_code == 0x76e) goto switchD_1400035ab_caseD_64;
              }
            }
            else if (error_code < 0x776) {
              if (error_code == 0x775) goto switchD_1400035ab_caseD_6b;
              if (error_code == 0x770) goto switchD_1400035ab_caseD_66;
              if (error_code == 0x771) goto switchD_1400035ab_caseD_67;
              if (error_code == 0x772) goto switchD_1400035ab_caseD_68;
              if (error_code == 0x773) goto switchD_1400035ab_caseD_69;
              if (error_code == 0x774) goto switchD_1400035ab_caseD_6a;
            }
            else {
              if (error_code == 0x776) goto switchD_1400035ab_caseD_6c;
              if (error_code == 0x777) goto switchD_1400035ab_caseD_6d;
              if (error_code == 0x778) goto switchD_1400035ab_caseD_6e;
              if (error_code == 0x779) goto switchD_1400035ab_caseD_6f;
            }
          }
          else if (error_code < 0x7d1) {
            if (error_code == 2000) goto switchD_1400035ab_caseD_82;
            switch(error_code) {
            case 0x77b:
              goto switchD_1400035ab_caseD_71;
            case 0x77c:
              goto switchD_1400035ab_caseD_72;
            case 0x77d:
              goto switchD_1400035ab_caseD_73;
            case 0x77e:
              goto switchD_1400035ab_caseD_74;
            case 0x77f:
              goto switchD_1400035ab_caseD_75;
            case 0x780:
              goto switchD_1400035ab_caseD_76;
            case 0x781:
              goto switchD_1400035ab_caseD_77;
            case 0x782:
              goto switchD_1400035ab_caseD_78;
            case 0x783:
              goto switchD_1400035ab_caseD_79;
            case 0x784:
              goto switchD_1400035ab_caseD_7a;
            case 0x785:
              goto switchD_1400035ab_caseD_7b;
            case 0x786:
              goto switchD_1400035ab_caseD_7c;
            case 0x787:
              goto switchD_1400035ab_caseD_7d;
            case 0x788:
              goto switchD_1400035ab_caseD_7e;
            case 0x789:
              goto switchD_1400035ab_caseD_7f;
            case 0x78a:
              goto switchD_1400035ab_caseD_80;
            case 0x78b:
              goto switchD_1400035ab_caseD_81;
            }
          }
          else {
            if (error_code == 0x7d1) goto switchD_1400035ab_caseD_83;
            if (error_code == 0x7d2) goto switchD_1400035ab_caseD_84;
          }
        }
        else if (error_code < 0x963) {
          if (error_code == 0x962) {
LAB_140009f1c:
            return "ERROR_ACTIVE_CONNECTIONS";  // ERROR_ACTIVE_CONNECTIONS
          }
          if (error_code < 0x7e3) {
            if (error_code == 0x7e2) goto switchD_1400035ab_caseD_90;
            if (error_code < 0x7de) {
              if (error_code == 0x7dd) goto switchD_1400035ab_caseD_8b;
              if (error_code == 0x7d4) goto switchD_1400035ab_caseD_86;
              if (error_code == 0x7d5) goto switchD_1400035ab_caseD_87;
              if (error_code == 0x7da) goto switchD_1400035ab_caseD_88;
              if (error_code == 0x7db) goto switchD_1400035ab_caseD_89;
              if (error_code == 0x7dc) goto switchD_1400035ab_caseD_8a;
            }
            else {
              if (error_code == 0x7de) goto switchD_1400035ab_caseD_8c;
              if (error_code == 0x7df) goto switchD_1400035ab_caseD_8d;
              if (error_code == 0x7e0) goto switchD_1400035ab_caseD_8e;
              if (error_code == 0x7e1) goto switchD_1400035ab_caseD_8f;
            }
          }
          else {
            if (error_code == 0x7e3) goto switchD_1400035ab_caseD_91;
            if (error_code == 0x7e4) goto switchD_1400035ab_caseD_92;
            if (error_code == 0x7e5) goto switchD_1400035ab_caseD_93;
            if (error_code == 0x7e6) goto switchD_1400035ab_caseD_94;
            if (error_code == 0x83c) goto switchD_1400035ab_caseD_95;
            if (error_code == 0x83d) goto switchD_1400035ab_caseD_96;
            if (error_code == 0x89a) goto LAB_140009ee4;
            if (error_code == 0x8ca) goto LAB_140009edc;
            if (error_code == 0x961) goto LAB_140009ed4;
          }
        }
        else if (error_code < 0xbc2) {
          if (error_code == 0xbc1) {
LAB_140009fcc:
            return "ERROR_PRINTER_HAS_JOBS_QUEUED";  // ERROR_PRINTER_HAS_JOBS_QUEUED
          }
          if (error_code < 0xbbd) {
            if (error_code == 0xbbc) {
LAB_14000369a:
              return "ERROR_SPL_NO_ADDJOB";  // ERROR_SPL_NO_ADDJOB
            }
            if (error_code == 0x964) {
LAB_140009f89:
              return "ERROR_DEVICE_IN_USE";  // ERROR_DEVICE_IN_USE
            }
            if (error_code == 3000) {
LAB_140009f81:
              return "ERROR_UNKNOWN_PRINT_MONITOR";  // ERROR_UNKNOWN_PRINT_MONITOR
            }
            if (error_code == 0xbb9) {
LAB_140009f79:
              return "ERROR_PRINTER_DRIVER_IN_USE";  // ERROR_PRINTER_DRIVER_IN_USE
            }
            if (error_code == 0xbba) {
LAB_140009f71:
              return "ERROR_SPOOL_FILE_NOT_FOUND";  // ERROR_SPOOL_FILE_NOT_FOUND
            }
            if (error_code == 0xbbb) {
LAB_140009f69:
              return "ERROR_SPL_NO_STARTDOC";  // ERROR_SPL_NO_STARTDOC
            }
          }
          else {
            if (error_code == 0xbbd) goto LAB_140009fc4;
            if (error_code == 0xbbe) goto LAB_140009fbc;
            if (error_code == 0xbbf) goto LAB_140009fb4;
            if (error_code == 0xbc0) goto LAB_140009fac;
          }
        }
        else {
          if (error_code == 0xbc2) {
LAB_14000a047:
            return "ERROR_SUCCESS_REBOOT_REQUIRED";  // ERROR_SUCCESS_REBOOT_REQUIRED
          }
          if (error_code == 0xbc3) {
LAB_14000a03f:
            return "ERROR_SUCCESS_RESTART_REQUIRED";  // ERROR_SUCCESS_RESTART_REQUIRED
          }
          if (error_code == 0xbc4) {
LAB_14000a037:
            return "ERROR_PRINTER_NOT_FOUND";  // ERROR_PRINTER_NOT_FOUND
          }
          if (error_code == 0xbc5) {
LAB_14000a02f:
            return "ERROR_PRINTER_DRIVER_WARNED";  // ERROR_PRINTER_DRIVER_WARNED
          }
          if (error_code == 0xbc6) {
LAB_14000370e:
            return "ERROR_PRINTER_DRIVER_BLOCKED";  // ERROR_PRINTER_DRIVER_BLOCKED
          }
          if (error_code == 4000) goto LAB_14000a027;
          if (error_code == 0xfa1) goto LAB_14000a01f;
          if (error_code == 0xfa2) goto LAB_14000a017;
          if (error_code == 0xfa3) goto LAB_14000a00f;
        }
      }
      else if (error_code < 0x10e5) {
        if (error_code == 0x10e4) {
switchD_14000391f_caseD_800710e4:
          return "ERROR_UNABLE_TO_LOAD_MEDIUM";  // ERROR_UNABLE_TO_LOAD_MEDIUM
        }
        if (error_code < 0x10d0) {
          if (error_code == 0x10cf) {
LAB_14000a1c0:
            return "ERROR_DRIVE_MEDIA_MISMATCH";  // ERROR_DRIVE_MEDIA_MISMATCH
          }
          if (error_code < 0x1070) {
            if (error_code == 0x106f) {
LAB_14000a126:
              return "ERROR_WMI_GUID_DISCONNECTED";  // ERROR_WMI_GUID_DISCONNECTED
            }
            if (error_code < 0x106b) {
              if (error_code == 0x106a) goto LAB_14000a0e3;
              if (error_code == 0xfa5) {
LAB_14000a0db:
                return "ERROR_REC_NON_EXISTENT";  // ERROR_REC_NON_EXISTENT
              }
              if (error_code == 0xfa6) {
LAB_14000a0d3:
                return "ERROR_RPL_NOT_ALLOWED";  // ERROR_RPL_NOT_ALLOWED
              }
              if (error_code == 0x1004) {
LAB_14000a0cb:
                return "ERROR_DHCP_ADDRESS_CONFLICT";  // ERROR_DHCP_ADDRESS_CONFLICT
              }
              if (error_code == 0x1068) {
LAB_14000a0c3:
                return "ERROR_WMI_GUID_NOT_FOUND";  // ERROR_WMI_GUID_NOT_FOUND
              }
              if (error_code == 0x1069) {
LAB_14000a0bb:
                return "ERROR_WMI_INSTANCE_NOT_FOUND";  // ERROR_WMI_INSTANCE_NOT_FOUND
              }
            }
            else {
              if (error_code == 0x106b) goto LAB_14000a11e;
              if (error_code == 0x106c) goto LAB_14000a116;
              if (error_code == 0x106d) goto LAB_14000a10e;
              if (error_code == 0x106e) goto LAB_14000a106;
            }
          }
          else if (error_code < 0x1076) {
            if (error_code == 0x1075) {
LAB_14000a17d:
              return "ERROR_WMI_READ_ONLY";  // ERROR_WMI_READ_ONLY
            }
            if (error_code == 0x1070) {
LAB_14000a175:
              return "ERROR_WMI_SERVER_UNAVAILABLE";  // ERROR_WMI_SERVER_UNAVAILABLE
            }
            if (error_code == 0x1071) {
LAB_14000a16d:
              return "ERROR_WMI_DP_FAILED";  // ERROR_WMI_DP_FAILED
            }
            if (error_code == 0x1072) {
LAB_1400037f6:
              return "ERROR_WMI_INVALID_MOF";  // ERROR_WMI_INVALID_MOF
            }
            if (error_code == 0x1073) goto LAB_14000a165;
            if (error_code == 0x1074) goto LAB_14000a15d;
          }
          else {
            if (error_code == 0x1076) {
LAB_14000a1b8:
              return "ERROR_WMI_SET_FAILURE";  // ERROR_WMI_SET_FAILURE
            }
            if (error_code == 0x10cc) {
LAB_14000a1b0:
              return "ERROR_INVALID_MEDIA";  // ERROR_INVALID_MEDIA
            }
            if (error_code == 0x10cd) {
LAB_14000a1a8:
              return "ERROR_INVALID_LIBRARY";  // ERROR_INVALID_LIBRARY
            }
            if (error_code == 0x10ce) {
LAB_14000a1a0:
              return "ERROR_INVALID_MEDIA_POOL";  // ERROR_INVALID_MEDIA_POOL
            }
          }
        }
        else {
          switch(error_code) {
          case 0x10d0:
switchD_14000a1eb_caseD_10d0:
            return "ERROR_MEDIA_OFFLINE";  // ERROR_MEDIA_OFFLINE
          case 0x10d1:
switchD_14000a1eb_caseD_10d1:
            return "ERROR_LIBRARY_OFFLINE";  // ERROR_LIBRARY_OFFLINE
          case 0x10d2:
switchD_14000a1eb_caseD_10d2:
            return "ERROR_EMPTY";  // ERROR_EMPTY
          case 0x10d3:
switchD_14000a1eb_caseD_10d3:
            return "ERROR_NOT_EMPTY";  // ERROR_NOT_EMPTY
          case 0x10d4:
switchD_14000a1eb_caseD_10d4:
            return "ERROR_MEDIA_UNAVAILABLE";  // ERROR_MEDIA_UNAVAILABLE
          case 0x10d5:
switchD_14000a1eb_caseD_10d5:
            return "ERROR_RESOURCE_DISABLED";  // ERROR_RESOURCE_DISABLED
          case 0x10d6:
switchD_14000a1eb_caseD_10d6:
            return "ERROR_INVALID_CLEANER";  // ERROR_INVALID_CLEANER
          case 0x10d7:
switchD_14000a1eb_caseD_10d7:
            return "ERROR_UNABLE_TO_CLEAN";  // ERROR_UNABLE_TO_CLEAN
          case 0x10d8:
switchD_14000a1eb_caseD_10d8:
            return "ERROR_OBJECT_NOT_FOUND";  // ERROR_OBJECT_NOT_FOUND
          case 0x10d9:
switchD_14000a1eb_caseD_10d9:
            return "ERROR_DATABASE_FAILURE";  // ERROR_DATABASE_FAILURE
          case 0x10da:
switchD_14000a1eb_caseD_10da:
            return "ERROR_DATABASE_FULL";  // ERROR_DATABASE_FULL
          case 0x10db:
            goto switchD_14000a1eb_caseD_10db;
          case 0x10dc:
            goto switchD_14000391f_caseD_800710dc;
          case 0x10dd:
            goto switchD_14000391f_caseD_800710dd;
          case 0x10de:
            goto switchD_14000391f_caseD_800710de;
          case 0x10df:
            goto switchD_14000391f_caseD_800710df;
          case 0x10e0:
            goto switchD_14000391f_caseD_800710e0;
          case 0x10e1:
            goto switchD_14000391f_caseD_800710e1;
          case 0x10e2:
            goto switchD_14000391f_caseD_800710e2;
          case 0x10e3:
            goto switchD_14000391f_caseD_800710e3;
          }
        }
      }
      else if (error_code < 0x1127) {
        if (error_code == 0x1126) {
LAB_14000a3a7:
          return "ERROR_NOT_A_REPARSE_POINT";  // ERROR_NOT_A_REPARSE_POINT
        }
        if (error_code < 0x10ef) {
          if (error_code == 0x10ee) goto LAB_14000a323;
          if (error_code == 0x10e5) goto switchD_14000391f_caseD_800710e5;
          if (error_code == 0x10e6) goto switchD_14000391f_caseD_800710e6;
          if (error_code == 0x10e7) goto switchD_14000391f_caseD_800710e7;
          if (error_code == 0x10e8) goto switchD_14000391f_caseD_800710e8;
          if (error_code == 0x10e9) goto switchD_14000391f_caseD_800710e9;
          if (error_code == 0x10ea) goto switchD_14000391f_caseD_800710ea;
          if (error_code == 0x10eb) goto switchD_14000391f_caseD_800710eb;
          if (error_code == 0x10ec) goto switchD_14000391f_caseD_800710ec;
          if (error_code == 0x10ed) goto switchD_14000391f_caseD_800710ed;
        }
        else {
          if (error_code == 0x10ef) {
LAB_14000a39f:
            return "ERROR_CANT_DELETE_LAST_ITEM";  // ERROR_CANT_DELETE_LAST_ITEM
          }
          if (error_code == 0x10f0) {
LAB_14000a397:
            return "ERROR_MESSAGE_EXCEEDS_MAX_SIZE";  // ERROR_MESSAGE_EXCEEDS_MAX_SIZE
          }
          if (error_code == 0x10f1) {
LAB_14000a38f:
            return "ERROR_VOLUME_CONTAINS_SYS_FILES";  // ERROR_VOLUME_CONTAINS_SYS_FILES
          }
          if (error_code == 0x10f2) {
LAB_14000a387:
            return "ERROR_INDIGENOUS_TYPE";  // ERROR_INDIGENOUS_TYPE
          }
          if (error_code == 0x10f3) {
LAB_14000a37f:
            return "ERROR_NO_SUPPORTING_DRIVES";  // ERROR_NO_SUPPORTING_DRIVES
          }
          if (error_code == 0x10f4) {
LAB_14000a377:
            return "ERROR_CLEANER_CARTRIDGE_INSTALLED";  // ERROR_CLEANER_CARTRIDGE_INSTALLED
          }
          if (error_code == 0x10fe) {
LAB_14000a36f:
            return "ERROR_FILE_OFFLINE";  // ERROR_FILE_OFFLINE
          }
          if (error_code == 0x10ff) {
LAB_14000a367:
            return "ERROR_REMOTE_STORAGE_NOT_ACTIVE";  // ERROR_REMOTE_STORAGE_NOT_ACTIVE
          }
          if (error_code == 0x1100) {
LAB_14000a35f:
            return "ERROR_REMOTE_STORAGE_MEDIA_ERROR";  // ERROR_REMOTE_STORAGE_MEDIA_ERROR
          }
        }
      }
      else if (error_code < 0x138f) {
        if (error_code == 0x138e) goto switchD_140003a5e_caseD_8007138e;
        if (error_code < 0x138a) {
          if (error_code == 0x1389) {
LAB_14000a415:
            return "ERROR_DEPENDENT_RESOURCE_EXISTS";  // ERROR_DEPENDENT_RESOURCE_EXISTS
          }
          if (error_code == 0x1127) goto LAB_14000a40d;
          if (error_code == 0x1128) goto LAB_14000a405;
          if (error_code == 0x1129) goto LAB_14000a3fd;
          if (error_code == 0x112a) goto LAB_14000a3f5;
          if (error_code == 0x1194) goto LAB_14000a3ed;
        }
        else {
          if (error_code == 0x138a) {
LAB_14000a44c:
            return "ERROR_DEPENDENCY_NOT_FOUND";  // ERROR_DEPENDENCY_NOT_FOUND
          }
          if (error_code == 0x138b) {
LAB_14000a444:
            return "ERROR_DEPENDENCY_ALREADY_EXISTS";  // ERROR_DEPENDENCY_ALREADY_EXISTS
          }
          if (error_code == 0x138c) {
LAB_140003a33:
            return "ERROR_RESOURCE_NOT_ONLINE";  // ERROR_RESOURCE_NOT_ONLINE
          }
          if (error_code == 0x138d) goto LAB_14000a43c;
        }
      }
      else if (error_code < 0x1395) {
        if (error_code == 0x1394) goto switchD_140003a5e_caseD_80071394;
        if (error_code == 0x138f) goto switchD_140003a5e_caseD_8007138f;
        if (error_code == 0x1390) goto switchD_140003a5e_caseD_80071390;
        if (error_code == 0x1391) goto switchD_140003a5e_caseD_80071391;
        if (error_code == 0x1392) goto switchD_140003a5e_caseD_80071392;
        if (error_code == 0x1393) goto switchD_140003a5e_caseD_80071393;
      }
      else {
        if (error_code == 0x1395) goto switchD_140003a5e_caseD_80071395;
        if (error_code == 0x1396) goto switchD_140003a5e_caseD_80071396;
        if (error_code == 0x1397) goto switchD_140003a5e_caseD_80071397;
        if (error_code == 0x1398) goto switchD_140003a5e_caseD_80071398;
      }
    }
    else if (error_code < 0x1703) {
      if (error_code == 0x1702) {
LAB_14000a76a:
        return "ERROR_CLUSTER_MEMBERSHIP_INVALID_STATE";  // ERROR_CLUSTER_MEMBERSHIP_INVALID_STATE
      }
      switch(error_code) {
      case 0x139a:
switchD_140003a5e_caseD_8007139a:
        return "ERROR_RESMON_ONLINE_FAILED";  // ERROR_RESMON_ONLINE_FAILED
      case 0x139b:
switchD_140003a5e_caseD_8007139b:
        return "ERROR_RESOURCE_ONLINE";  // ERROR_RESOURCE_ONLINE
      case 0x139c:
switchD_140003a5e_caseD_8007139c:
        return "ERROR_QUORUM_RESOURCE";  // ERROR_QUORUM_RESOURCE
      case 0x139d:
switchD_140003a5e_caseD_8007139d:
        return "ERROR_NOT_QUORUM_CAPABLE";  // ERROR_NOT_QUORUM_CAPABLE
      case 0x139e:
switchD_140003a5e_caseD_8007139e:
        return "ERROR_CLUSTER_SHUTTING_DOWN";  // ERROR_CLUSTER_SHUTTING_DOWN
      case 0x139f:
switchD_140003a5e_caseD_8007139f:
        return "ERROR_INVALID_STATE";  // ERROR_INVALID_STATE
      case 0x13a0:
switchD_14000a530_caseD_13a0:
        return "ERROR_RESOURCE_PROPERTIES_STORED";  // ERROR_RESOURCE_PROPERTIES_STORED
      case 0x13a1:
switchD_140003a83_caseD_800713a1:
        return "ERROR_NOT_QUORUM_CLASS";  // ERROR_NOT_QUORUM_CLASS
      case 0x13a2:
switchD_140003a83_caseD_800713a2:
        return "ERROR_CORE_RESOURCE";  // ERROR_CORE_RESOURCE
      case 0x13a3:
switchD_140003a83_caseD_800713a3:
        return "ERROR_QUORUM_RESOURCE_ONLINE_FAILED";  // ERROR_QUORUM_RESOURCE_ONLINE_FAILED
      case 0x13a4:
switchD_140003a83_caseD_800713a4:
        return "ERROR_QUORUMLOG_OPEN_FAILED";  // ERROR_QUORUMLOG_OPEN_FAILED
      case 0x13a5:
switchD_140003a83_caseD_800713a5:
        return "ERROR_CLUSTERLOG_CORRUPT";  // ERROR_CLUSTERLOG_CORRUPT
      case 0x13a6:
switchD_140003a83_caseD_800713a6:
        return "ERROR_CLUSTERLOG_RECORD_EXCEEDS_MAXSIZE";  // ERROR_CLUSTERLOG_RECORD_EXCEEDS_MAXSIZE
      case 0x13a7:
switchD_140003a83_caseD_800713a7:
        return "ERROR_CLUSTERLOG_EXCEEDS_MAXSIZE";  // ERROR_CLUSTERLOG_EXCEEDS_MAXSIZE
      case 0x13a8:
switchD_140003a83_caseD_800713a8:
        return "ERROR_CLUSTERLOG_CHKPOINT_NOT_FOUND";  // ERROR_CLUSTERLOG_CHKPOINT_NOT_FOUND
      case 0x13a9:
switchD_140003a83_caseD_800713a9:
        return "ERROR_CLUSTERLOG_NOT_ENOUGH_SPACE";  // ERROR_CLUSTERLOG_NOT_ENOUGH_SPACE
      case 0x13aa:
switchD_140003a83_caseD_800713aa:
        return "ERROR_QUORUM_OWNER_ALIVE";  // ERROR_QUORUM_OWNER_ALIVE
      case 0x13ab:
switchD_140003a83_caseD_800713ab:
        return "ERROR_NETWORK_NOT_AVAILABLE";  // ERROR_NETWORK_NOT_AVAILABLE
      case 0x13ac:
switchD_140003a83_caseD_800713ac:
        return "ERROR_NODE_NOT_AVAILABLE";  // ERROR_NODE_NOT_AVAILABLE
      case 0x13ad:
switchD_140003a83_caseD_800713ad:
        return "ERROR_ALL_NODES_NOT_AVAILABLE";  // ERROR_ALL_NODES_NOT_AVAILABLE
      case 0x13ae:
switchD_140003a83_caseD_800713ae:
        return "ERROR_RESOURCE_FAILED";  // ERROR_RESOURCE_FAILED
      case 0x13af:
switchD_140003a83_caseD_800713af:
        return "ERROR_CLUSTER_INVALID_NODE";  // ERROR_CLUSTER_INVALID_NODE
      case 0x13b0:
switchD_140003a83_caseD_800713b0:
        return "ERROR_CLUSTER_NODE_EXISTS";  // ERROR_CLUSTER_NODE_EXISTS
      case 0x13b1:
switchD_140003a83_caseD_800713b1:
        return "ERROR_CLUSTER_JOIN_IN_PROGRESS";  // ERROR_CLUSTER_JOIN_IN_PROGRESS
      case 0x13b2:
switchD_140003a83_caseD_800713b2:
        return "ERROR_CLUSTER_NODE_NOT_FOUND";  // ERROR_CLUSTER_NODE_NOT_FOUND
      case 0x13b3:
switchD_140003a83_caseD_800713b3:
        return "ERROR_CLUSTER_LOCAL_NODE_NOT_FOUND";  // ERROR_CLUSTER_LOCAL_NODE_NOT_FOUND
      case 0x13b4:
switchD_140003a83_caseD_800713b4:
        return "ERROR_CLUSTER_NETWORK_EXISTS";  // ERROR_CLUSTER_NETWORK_EXISTS
      case 0x13b5:
switchD_140003a83_caseD_800713b5:
        return "ERROR_CLUSTER_NETWORK_NOT_FOUND";  // ERROR_CLUSTER_NETWORK_NOT_FOUND
      case 0x13b6:
switchD_140003a83_caseD_800713b6:
        return "ERROR_CLUSTER_NETINTERFACE_EXISTS";  // ERROR_CLUSTER_NETINTERFACE_EXISTS
      case 0x13b7:
switchD_140003a83_caseD_800713b7:
        return "ERROR_CLUSTER_NETINTERFACE_NOT_FOUND";  // ERROR_CLUSTER_NETINTERFACE_NOT_FOUND
      case 0x13b8:
switchD_140003a83_caseD_800713b8:
        return "ERROR_CLUSTER_INVALID_REQUEST";  // ERROR_CLUSTER_INVALID_REQUEST
      case 0x13b9:
switchD_140003a83_caseD_800713b9:
        return "ERROR_CLUSTER_INVALID_NETWORK_PROVIDER";  // ERROR_CLUSTER_INVALID_NETWORK_PROVIDER
      case 0x13ba:
switchD_140003a83_caseD_800713ba:
        return "ERROR_CLUSTER_NODE_DOWN";  // ERROR_CLUSTER_NODE_DOWN
      case 0x13bb:
switchD_140003a83_caseD_800713bb:
        return "ERROR_CLUSTER_NODE_UNREACHABLE";  // ERROR_CLUSTER_NODE_UNREACHABLE
      case 0x13bc:
switchD_140003a83_caseD_800713bc:
        return "ERROR_CLUSTER_NODE_NOT_MEMBER";  // ERROR_CLUSTER_NODE_NOT_MEMBER
      case 0x13bd:
switchD_140003a83_caseD_800713bd:
        return "ERROR_CLUSTER_JOIN_NOT_IN_PROGRESS";  // ERROR_CLUSTER_JOIN_NOT_IN_PROGRESS
      case 0x13be:
switchD_140003a83_caseD_800713be:
        return "ERROR_CLUSTER_INVALID_NETWORK";  // ERROR_CLUSTER_INVALID_NETWORK
      case 0x13c0:
switchD_140003a83_caseD_800713c0:
        return "ERROR_CLUSTER_NODE_UP";  // ERROR_CLUSTER_NODE_UP
      case 0x13c1:
switchD_140003a83_caseD_800713c1:
        return "ERROR_CLUSTER_IPADDR_IN_USE";  // ERROR_CLUSTER_IPADDR_IN_USE
      case 0x13c2:
switchD_140003a83_caseD_800713c2:
        return "ERROR_CLUSTER_NODE_NOT_PAUSED";  // ERROR_CLUSTER_NODE_NOT_PAUSED
      case 0x13c3:
switchD_140003a83_caseD_800713c3:
        return "ERROR_CLUSTER_NO_SECURITY_CONTEXT";  // ERROR_CLUSTER_NO_SECURITY_CONTEXT
      case 0x13c4:
switchD_140003a83_caseD_800713c4:
        return "ERROR_CLUSTER_NETWORK_NOT_INTERNAL";  // ERROR_CLUSTER_NETWORK_NOT_INTERNAL
      case 0x13c5:
switchD_140003a83_caseD_800713c5:
        return "ERROR_CLUSTER_NODE_ALREADY_UP";  // ERROR_CLUSTER_NODE_ALREADY_UP
      case 0x13c6:
switchD_140003a83_caseD_800713c6:
        return "ERROR_CLUSTER_NODE_ALREADY_DOWN";  // ERROR_CLUSTER_NODE_ALREADY_DOWN
      case 0x13c7:
        goto switchD_14000a530_caseD_13c7;
      case 0x13c8:
switchD_140003ab7_caseD_800713c8:
        return "ERROR_CLUSTER_NETWORK_ALREADY_OFFLINE";  // ERROR_CLUSTER_NETWORK_ALREADY_OFFLINE
      case 0x13c9:
switchD_140003ab7_caseD_800713c9:
        return "ERROR_CLUSTER_NODE_ALREADY_MEMBER";  // ERROR_CLUSTER_NODE_ALREADY_MEMBER
      case 0x13ca:
switchD_140003ab7_caseD_800713ca:
        return "ERROR_CLUSTER_LAST_INTERNAL_NETWORK";  // ERROR_CLUSTER_LAST_INTERNAL_NETWORK
      case 0x13cb:
switchD_140003ab7_caseD_800713cb:
        return "ERROR_CLUSTER_NETWORK_HAS_DEPENDENTS";  // ERROR_CLUSTER_NETWORK_HAS_DEPENDENTS
      case 0x13cc:
switchD_140003ab7_caseD_800713cc:
        return "ERROR_INVALID_OPERATION_ON_QUORUM";  // ERROR_INVALID_OPERATION_ON_QUORUM
      case 0x13cd:
switchD_140003ab7_caseD_800713cd:
        return "ERROR_DEPENDENCY_NOT_ALLOWED";  // ERROR_DEPENDENCY_NOT_ALLOWED
      case 0x13ce:
switchD_140003ab7_caseD_800713ce:
        return "ERROR_CLUSTER_NODE_PAUSED";  // ERROR_CLUSTER_NODE_PAUSED
      case 0x13cf:
switchD_140003ab7_caseD_800713cf:
        return "ERROR_NODE_CANT_HOST_RESOURCE";  // ERROR_NODE_CANT_HOST_RESOURCE
      case 0x13d0:
switchD_140003ab7_caseD_800713d0:
        return "ERROR_CLUSTER_NODE_NOT_READY";  // ERROR_CLUSTER_NODE_NOT_READY
      case 0x13d1:
switchD_140003ab7_caseD_800713d1:
        return "ERROR_CLUSTER_NODE_SHUTTING_DOWN";  // ERROR_CLUSTER_NODE_SHUTTING_DOWN
      case 0x13d2:
switchD_140003ab7_caseD_800713d2:
        return "ERROR_CLUSTER_JOIN_ABORTED";  // ERROR_CLUSTER_JOIN_ABORTED
      case 0x13d3:
switchD_140003ab7_caseD_800713d3:
        return "ERROR_CLUSTER_INCOMPATIBLE_VERSIONS";  // ERROR_CLUSTER_INCOMPATIBLE_VERSIONS
      case 0x13d4:
switchD_140003ab7_caseD_800713d4:
        return "ERROR_CLUSTER_MAXNUM_OF_RESOURCES_EXCEEDED";  // ERROR_CLUSTER_MAXNUM_OF_RESOURCES_EXCEEDED
      case 0x13d5:
switchD_140003ab7_caseD_800713d5:
        return "ERROR_CLUSTER_SYSTEM_CONFIG_CHANGED";  // ERROR_CLUSTER_SYSTEM_CONFIG_CHANGED
      case 0x13d6:
switchD_140003ab7_caseD_800713d6:
        return "ERROR_CLUSTER_RESOURCE_TYPE_NOT_FOUND";  // ERROR_CLUSTER_RESOURCE_TYPE_NOT_FOUND
      case 0x13d7:
switchD_140003ab7_caseD_800713d7:
        return "ERROR_CLUSTER_RESTYPE_NOT_SUPPORTED";  // ERROR_CLUSTER_RESTYPE_NOT_SUPPORTED
      case 0x13d8:
switchD_140003ab7_caseD_800713d8:
        return "ERROR_CLUSTER_RESNAME_NOT_FOUND";  // ERROR_CLUSTER_RESNAME_NOT_FOUND
      case 0x13d9:
switchD_140003ab7_caseD_800713d9:
        return "ERROR_CLUSTER_NO_RPC_PACKAGES_REGISTERED";  // ERROR_CLUSTER_NO_RPC_PACKAGES_REGISTERED
      case 0x13da:
switchD_140003ab7_caseD_800713da:
        return "ERROR_CLUSTER_OWNER_NOT_IN_PREFLIST";  // ERROR_CLUSTER_OWNER_NOT_IN_PREFLIST
      case 0x13db:
switchD_140003ab7_caseD_800713db:
        return "ERROR_CLUSTER_DATABASE_SEQMISMATCH";  // ERROR_CLUSTER_DATABASE_SEQMISMATCH
      case 0x13dc:
switchD_140003ab7_caseD_800713dc:
        return "ERROR_RESMON_INVALID_STATE";  // ERROR_RESMON_INVALID_STATE
      case 0x13dd:
switchD_140003ab7_caseD_800713dd:
        return "ERROR_CLUSTER_GUM_NOT_LOCKER";  // ERROR_CLUSTER_GUM_NOT_LOCKER
      case 0x13de:
switchD_140003ab7_caseD_800713de:
        return "ERROR_QUORUM_DISK_NOT_FOUND";  // ERROR_QUORUM_DISK_NOT_FOUND
      case 0x13df:
switchD_140003ab7_caseD_800713df:
        return "ERROR_DATABASE_BACKUP_CORRUPT";  // ERROR_DATABASE_BACKUP_CORRUPT
      case 0x13e0:
switchD_140003ab7_caseD_800713e0:
        return "ERROR_CLUSTER_NODE_ALREADY_HAS_DFS_ROOT";  // ERROR_CLUSTER_NODE_ALREADY_HAS_DFS_ROOT
      case 0x13e1:
switchD_140003ab7_caseD_800713e1:
        return "ERROR_RESOURCE_PROPERTY_UNCHANGEABLE";  // ERROR_RESOURCE_PROPERTY_UNCHANGEABLE
      }
    }
    else if (error_code < 0x203a) {
      if (error_code == 0x2039) goto switchD_140003e45_caseD_80072039;
      if (error_code < 0x1b92) {
        if (error_code == 0x1b91) {
LAB_14000ab63:
          return "ERROR_CTX_SHADOW_NOT_RUNNING";  // ERROR_CTX_SHADOW_NOT_RUNNING
        }
        if (error_code < 0x1b5e) {
          if (error_code == 0x1b5d) goto switchD_140003c44_caseD_80071b5d;
          if (error_code < 0x1777) {
            if (error_code == 0x1776) {
switchD_140003beb_caseD_80071776:
              return "ERROR_NO_USER_KEYS";  // ERROR_NO_USER_KEYS
            }
            if (error_code < 0x170c) {
              if (error_code == 0x170b) goto LAB_14000a834;
              if (error_code == 0x1703) goto LAB_14000a82c;
              if (error_code == 0x1704) goto LAB_14000a824;
              if (error_code == 0x1705) goto LAB_14000a81c;
              if (error_code == 0x1706) goto LAB_14000a814;
              if (error_code == 0x1707) goto LAB_14000a80c;
              if (error_code == 0x1708) goto LAB_14000a804;
              if (error_code == 0x1709) goto LAB_140003b55;
              if (error_code == 0x170a) goto LAB_14000a7fc;
            }
            else {
              if (error_code == 0x170c) goto LAB_14000a892;
              if (error_code == 6000) goto LAB_14000a88a;
              if (error_code == 0x1771) goto LAB_14000a882;
              if (error_code == 0x1772) goto LAB_14000a87a;
              if (error_code == 0x1773) goto LAB_14000a872;
              if (error_code == 0x1774) goto LAB_140003bb1;
              if (error_code == 0x1775) goto LAB_14000a86a;
            }
          }
          else if (error_code < 0x1780) {
            if (error_code == 0x177f) goto switchD_140003beb_caseD_8007177f;
            if (error_code == 0x1777) goto switchD_140003beb_caseD_80071777;
            if (error_code == 0x1778) goto switchD_140003beb_caseD_80071778;
            if (error_code == 0x1779) goto switchD_140003beb_caseD_80071779;
            if (error_code == 0x177a) goto switchD_140003beb_caseD_8007177a;
            if (error_code == 0x177b) goto switchD_140003beb_caseD_8007177b;
            if (error_code == 0x177c) goto switchD_140003beb_caseD_8007177c;
            if (error_code == 0x177d) goto switchD_140003beb_caseD_8007177d;
            if (error_code == 0x177e) goto switchD_140003beb_caseD_8007177e;
          }
          else {
            if (error_code == 0x1780) goto switchD_140003beb_caseD_80071780;
            if (error_code == 0x17e6) goto LAB_14000a975;
            if (error_code == 0x1838) goto LAB_14000a96d;
            if (error_code == 0x1b59) goto LAB_14000a965;
            if (error_code == 0x1b5a) goto LAB_140003c11;
            if (error_code == 0x1b5b) goto LAB_14000a95d;
            if (error_code == 0x1b5c) goto switchD_140003c44_caseD_80071b5c;
          }
        }
        else if (error_code < 0x1b7c) {
          if (error_code == 0x1b7b) goto switchD_140003c44_caseD_80071b7b;
          if (error_code < 0x1b67) {
            if (error_code == 0x1b66) goto switchD_140003c44_caseD_80071b66;
            if (error_code == 0x1b5e) goto switchD_140003c44_caseD_80071b5e;
            if (error_code == 0x1b5f) goto switchD_140003c44_caseD_80071b5f;
            if (error_code == 0x1b60) goto switchD_140003c44_caseD_80071b60;
            if (error_code == 0x1b61) goto switchD_140003c44_caseD_80071b61;
            if (error_code == 0x1b62) goto switchD_140003c44_caseD_80071b62;
            if (error_code == 0x1b63) goto switchD_140003c44_caseD_80071b63;
            if (error_code == 0x1b64) goto switchD_140003c44_caseD_80071b64;
            if (error_code == 0x1b65) goto switchD_140003c44_caseD_80071b65;
          }
          else {
            if (error_code == 0x1b67) goto switchD_140003c44_caseD_80071b67;
            if (error_code == 0x1b68) goto switchD_140003c44_caseD_80071b68;
            if (error_code == 0x1b69) goto switchD_140003c44_caseD_80071b69;
            if (error_code == 0x1b6e) goto switchD_140003c44_caseD_80071b6e;
            if (error_code == 0x1b6f) goto switchD_140003c44_caseD_80071b6f;
            if (error_code == 0x1b70) goto switchD_140003c44_caseD_80071b70;
            if (error_code == 0x1b71) goto switchD_140003c44_caseD_80071b71;
          }
        }
        else if (error_code < 0x1b8a) {
          if (error_code == 0x1b89) goto switchD_140003c44_caseD_80071b89;
          if (error_code == 0x1b7d) goto switchD_140003c44_caseD_80071b7d;
          if (error_code == 0x1b7e) goto switchD_140003c44_caseD_80071b7e;
          if (error_code == 0x1b80) goto switchD_140003c44_caseD_80071b80;
          if (error_code == 0x1b81) goto switchD_140003c44_caseD_80071b81;
          if (error_code == 0x1b82) goto switchD_140003c44_caseD_80071b82;
          if (error_code == 0x1b84) goto switchD_140003c44_caseD_80071b84;
          if (error_code == 0x1b85) goto switchD_140003c44_caseD_80071b85;
        }
        else {
          if (error_code == 0x1b8a) goto switchD_140003c44_caseD_80071b8a;
          if (error_code == 0x1b8b) goto switchD_140003c44_caseD_80071b8b;
          if (error_code == 0x1b8c) goto switchD_140003c44_caseD_80071b8c;
          if (error_code == 0x1b8d) goto LAB_14000ab43;
          if (error_code == 0x1b8e) goto LAB_14000ab3b;
          if (error_code == 0x1b8f) goto LAB_14000ab33;
          if (error_code == 0x1b90) goto LAB_14000ab2b;
        }
      }
      else if (error_code < 0x2018) {
        if (error_code == 0x2017) goto switchD_140003e1d_caseD_80072017;
        if (error_code < 0x1f51) {
          if (error_code == 0x1f50) {
LAB_14000ac70:
            return "FRS_ERR_SYSVOL_DEMOTE";  // FRS_ERR_SYSVOL_DEMOTE
          }
          if (error_code < 0x1f49) {
            if (error_code == 0x1f48) {
LAB_14000ac0a:
              return "FRS_ERR_AUTHENTICATION";  // FRS_ERR_AUTHENTICATION
            }
            if (error_code == 0x1b92) {
LAB_14000ac02:
              return "ERROR_CTX_SHADOW_ENDED_BY_MODE_CHANGE";  // ERROR_CTX_SHADOW_ENDED_BY_MODE_CHANGE
            }
            if (error_code == 0x1f41) {
LAB_14000abfa:
              return "FRS_ERR_INVALID_API_SEQUENCE";  // FRS_ERR_INVALID_API_SEQUENCE
            }
            if (error_code == 0x1f42) {
LAB_140003ccf:
              return "FRS_ERR_STARTING_SERVICE";  // FRS_ERR_STARTING_SERVICE
            }
            if (error_code == 0x1f43) goto LAB_14000abf2;
            if (error_code == 0x1f44) goto LAB_14000abea;
            if (error_code == 0x1f45) goto LAB_14000abe2;
            if (error_code == 0x1f46) goto LAB_14000abda;
            if (error_code == 0x1f47) goto LAB_14000abd2;
          }
          else {
            if (error_code == 0x1f49) {
LAB_14000ac68:
              return "FRS_ERR_PARENT_INSUFFICIENT_PRIV";  // FRS_ERR_PARENT_INSUFFICIENT_PRIV
            }
            if (error_code == 0x1f4a) {
LAB_140003d2b:
              return "FRS_ERR_PARENT_AUTHENTICATION";  // FRS_ERR_PARENT_AUTHENTICATION
            }
            if (error_code == 0x1f4b) goto LAB_14000ac60;
            if (error_code == 0x1f4c) goto LAB_14000ac58;
            if (error_code == 0x1f4d) goto LAB_14000ac50;
            if (error_code == 0x1f4e) goto LAB_14000ac48;
            if (error_code == 0x1f4f) goto LAB_14000ac40;
          }
        }
        else if (error_code < 0x2010) {
          if (error_code == 0x200f) {
LAB_14000acf1:
            return "ERROR_DS_UNAVAILABLE";  // ERROR_DS_UNAVAILABLE
          }
          if (error_code == 0x1f51) {
LAB_14000ace9:
            return "FRS_ERR_INVALID_SERVICE_PARAMETER";  // FRS_ERR_INVALID_SERVICE_PARAMETER
          }
          if (error_code == 0x2008) {
LAB_140003d96:
            return "ERROR_DS_NOT_INSTALLED";  // ERROR_DS_NOT_INSTALLED
          }
          if (error_code == 0x2009) goto LAB_14000ace1;
          if (error_code == 0x200a) goto LAB_14000acd9;
          if (error_code == 0x200b) goto LAB_14000acd1;
          if (error_code == 0x200c) goto LAB_14000acc9;
          if (error_code == 0x200d) goto LAB_14000acc1;
          if (error_code == 0x200e) goto LAB_14000acb9;
        }
        else {
          if (error_code == 0x2010) {
LAB_140003df2:
            return "ERROR_DS_NO_RIDS_ALLOCATED";  // ERROR_DS_NO_RIDS_ALLOCATED
          }
          if (error_code == 0x2011) goto LAB_14000ad4f;
          if (error_code == 0x2012) goto switchD_140003e1d_caseD_80072012;
          if (error_code == 0x2013) goto switchD_140003e1d_caseD_80072013;
          if (error_code == 0x2014) goto switchD_140003e1d_caseD_80072014;
          if (error_code == 0x2015) goto switchD_140003e1d_caseD_80072015;
          if (error_code == 0x2016) goto switchD_140003e1d_caseD_80072016;
        }
      }
      else {
        switch(error_code) {
        case 0x2018:
          goto switchD_140003e1d_caseD_80072018;
        case 0x2019:
          goto switchD_140003e1d_caseD_80072019;
        case 0x201a:
          goto switchD_140003e1d_caseD_8007201a;
        case 0x201b:
          goto switchD_140003e1d_caseD_8007201b;
        case 0x201c:
          goto switchD_140003e1d_caseD_8007201c;
        case 0x201d:
          goto switchD_140003e1d_caseD_8007201d;
        case 0x201e:
          goto switchD_140003e1d_caseD_8007201e;
        case 0x2020:
          goto switchD_140003e1d_caseD_80072020;
        case 0x2021:
          goto switchD_140003e1d_caseD_80072021;
        case 0x2022:
          goto switchD_140003e1d_caseD_80072022;
        case 0x2023:
          goto switchD_140003e1d_caseD_80072023;
        case 0x2024:
          goto switchD_140003e1d_caseD_80072024;
        case 0x2025:
          goto switchD_140003e1d_caseD_80072025;
        case 0x2026:
          goto switchD_140003e1d_caseD_80072026;
        case 0x2027:
          goto switchD_140003e1d_caseD_80072027;
        case 0x2028:
          goto switchD_140003e1d_caseD_80072028;
        case 0x2029:
          goto switchD_140003e1d_caseD_80072029;
        case 0x202a:
          goto switchD_140003e1d_caseD_8007202a;
        case 0x202b:
          goto switchD_140003e1d_caseD_8007202b;
        case 0x202c:
          goto switchD_140003e1d_caseD_8007202c;
        case 0x202d:
          goto switchD_140003e1d_caseD_8007202d;
        case 0x202e:
          goto switchD_140003e1d_caseD_8007202e;
        case 0x202f:
          goto switchD_140003e1d_caseD_8007202f;
        case 0x2030:
          goto switchD_140003e1d_caseD_80072030;
        case 0x2031:
          goto switchD_14000ad82_caseD_2031;
        case 0x2032:
          goto switchD_140003e45_caseD_80072032;
        case 0x2033:
          goto switchD_140003e45_caseD_80072033;
        case 0x2034:
          goto switchD_140003e45_caseD_80072034;
        case 0x2035:
          goto switchD_140003e45_caseD_80072035;
        case 0x2036:
          goto switchD_140003e45_caseD_80072036;
        case 0x2037:
          goto switchD_140003e45_caseD_80072037;
        case 0x2038:
          goto switchD_140003e45_caseD_80072038;
        }
      }
    }
    else {
      switch(error_code) {
      case 0x203a:
        goto switchD_140003e45_caseD_8007203a;
      case 0x203b:
        goto switchD_140003e45_caseD_8007203b;
      case 0x203c:
        goto switchD_140003e45_caseD_8007203c;
      case 0x203d:
        goto switchD_140003e45_caseD_8007203d;
      case 0x203e:
        goto switchD_140003e45_caseD_8007203e;
      case 0x203f:
        goto switchD_140003e45_caseD_8007203f;
      case 0x2040:
        goto switchD_140003e45_caseD_80072040;
      case 0x2041:
        goto switchD_140003e45_caseD_80072041;
      case 0x2042:
        goto switchD_140003e45_caseD_80072042;
      case 0x2043:
        goto switchD_140003e45_caseD_80072043;
      case 0x2044:
        goto switchD_140003e45_caseD_80072044;
      case 0x2045:
        goto switchD_140003e45_caseD_80072045;
      case 0x2046:
        goto switchD_140003e45_caseD_80072046;
      case 0x206d:
        goto switchD_140003e45_caseD_8007206d;
      case 0x206e:
        goto switchD_140003e45_caseD_8007206e;
      case 0x206f:
        goto switchD_140003e45_caseD_8007206f;
      case 0x2070:
        goto switchD_140003e45_caseD_80072070;
      case 0x2071:
        goto switchD_140003e45_caseD_80072071;
      case 0x2072:
        goto switchD_140003e45_caseD_80072072;
      case 0x2073:
        goto switchD_140003e45_caseD_80072073;
      case 0x2074:
        goto switchD_140003e45_caseD_80072074;
      case 0x2075:
        goto switchD_140003e45_caseD_80072075;
      case 0x2076:
        goto switchD_140003e45_caseD_80072076;
      case 0x2077:
        goto switchD_140003e45_caseD_80072077;
      case 0x2078:
        goto switchD_140003e45_caseD_80072078;
      case 0x2079:
        goto switchD_140003e45_caseD_80072079;
      case 0x207a:
        goto switchD_140003e45_caseD_8007207a;
      case 0x207b:
        goto switchD_140003e45_caseD_8007207b;
      case 0x207c:
        goto switchD_140003e45_caseD_8007207c;
      case 0x207d:
        goto switchD_140003e45_caseD_8007207d;
      case 0x207e:
        goto switchD_140003e45_caseD_8007207e;
      case 0x2080:
        goto switchD_140003e45_caseD_80072080;
      case 0x2081:
        goto switchD_140003e45_caseD_80072081;
      case 0x2082:
        goto switchD_140003e45_caseD_80072082;
      case 0x2083:
        goto switchD_140003e45_caseD_80072083;
      case 0x2084:
        goto switchD_140003e45_caseD_80072084;
      case 0x2085:
        goto switchD_140003e45_caseD_80072085;
      case 0x2086:
        goto switchD_140003e45_caseD_80072086;
      case 0x2087:
        goto switchD_140003e45_caseD_80072087;
      case 0x2088:
        goto switchD_140003e45_caseD_80072088;
      case 0x2089:
        goto switchD_140003e45_caseD_80072089;
      case 0x208a:
        goto switchD_140003e45_caseD_8007208a;
      case 0x208b:
        goto switchD_140003e45_caseD_8007208b;
      case 0x208c:
        goto switchD_140003e45_caseD_8007208c;
      case 0x208d:
        goto switchD_140003e45_caseD_8007208d;
      case 0x208e:
        goto switchD_140003e45_caseD_8007208e;
      case 0x208f:
        goto switchD_140003e45_caseD_8007208f;
      case 0x2090:
        goto switchD_140003e45_caseD_80072090;
      case 0x2091:
        goto switchD_140003e45_caseD_80072091;
      case 0x2092:
        goto switchD_140003e45_caseD_80072092;
      case 0x2093:
        goto switchD_140003e45_caseD_80072093;
      case 0x2094:
        goto switchD_140003e45_caseD_80072094;
      case 0x2095:
        goto switchD_140003e45_caseD_80072095;
      case 0x2096:
        goto switchD_140003e45_caseD_80072096;
      case 0x2097:
        goto switchD_140003e45_caseD_80072097;
      case 0x2098:
        goto switchD_140003e45_caseD_80072098;
      case 0x2099:
        goto switchD_140003e45_caseD_80072099;
      case 0x209a:
        goto switchD_140003e45_caseD_8007209a;
      case 0x209b:
        goto switchD_140003e45_caseD_8007209b;
      case 0x209c:
        goto switchD_140003e45_caseD_8007209c;
      case 0x209d:
        goto switchD_140003e45_caseD_8007209d;
      case 0x209e:
        goto switchD_140003e45_caseD_8007209e;
      case 0x209f:
        goto switchD_140003e45_caseD_8007209f;
      case 0x20a0:
        goto switchD_140003e45_caseD_800720a0;
      case 0x20a1:
        goto switchD_140003e45_caseD_800720a1;
      case 0x20a2:
        goto switchD_140003e45_caseD_800720a2;
      case 0x20a3:
        goto switchD_140003e45_caseD_800720a3;
      case 0x20a4:
        goto switchD_140003e45_caseD_800720a4;
      case 0x20a5:
        goto switchD_140003e45_caseD_800720a5;
      case 0x20a6:
        goto switchD_140003e45_caseD_800720a6;
      case 0x20a7:
        goto switchD_140003e45_caseD_800720a7;
      case 0x20a8:
        goto switchD_140003e45_caseD_800720a8;
      case 0x20a9:
        goto switchD_140003e45_caseD_800720a9;
      case 0x20aa:
        goto switchD_140003e45_caseD_800720aa;
      case 0x20ab:
        goto switchD_140003e45_caseD_800720ab;
      case 0x20ac:
        goto switchD_140003e45_caseD_800720ac;
      case 0x20ad:
        goto switchD_140003e45_caseD_800720ad;
      case 0x20ae:
        goto switchD_140003e45_caseD_800720ae;
      case 0x20af:
        goto switchD_140003e45_caseD_800720af;
      case 0x20b0:
        goto switchD_140003e45_caseD_800720b0;
      case 0x20b1:
        goto switchD_140003e45_caseD_800720b1;
      case 0x20b2:
        goto switchD_140003e45_caseD_800720b2;
      case 0x20b3:
        goto switchD_140003e45_caseD_800720b3;
      case 0x20b4:
        goto switchD_140003e45_caseD_800720b4;
      case 0x20b5:
        goto switchD_140003e45_caseD_800720b5;
      case 0x20b6:
        goto switchD_140003e45_caseD_800720b6;
      case 0x20b7:
        goto switchD_140003e45_caseD_800720b7;
      case 0x20b8:
        goto switchD_140003e45_caseD_800720b8;
      case 0x20b9:
        goto switchD_140003e45_caseD_800720b9;
      case 0x20ba:
        goto switchD_140003e45_caseD_800720ba;
      case 0x20bb:
        goto switchD_140003e45_caseD_800720bb;
      case 0x20bc:
        goto switchD_140003e45_caseD_800720bc;
      case 0x20bd:
        goto switchD_140003e45_caseD_800720bd;
      case 0x20be:
        goto switchD_140003e45_caseD_800720be;
      case 0x20bf:
        goto switchD_140003e45_caseD_800720bf;
      case 0x20c0:
        goto switchD_140003e45_caseD_800720c0;
      case 0x20c1:
        goto switchD_140003e45_caseD_800720c1;
      case 0x20c2:
        goto switchD_140003e45_caseD_800720c2;
      case 0x20c3:
        goto switchD_140003e45_caseD_800720c3;
      case 0x20c4:
        goto switchD_140003e45_caseD_800720c4;
      case 0x20c5:
        goto switchD_140003e45_caseD_800720c5;
      case 0x20c6:
        goto switchD_140003e45_caseD_800720c6;
      case 0x20c7:
        goto switchD_140003e45_caseD_800720c7;
      case 0x20c8:
        goto switchD_140003e45_caseD_800720c8;
      case 0x20c9:
        goto switchD_140003e45_caseD_800720c9;
      case 0x20ca:
        goto switchD_140003e45_caseD_800720ca;
      case 0x20cb:
        goto switchD_140003e45_caseD_800720cb;
      case 0x20cc:
        goto switchD_140003e45_caseD_800720cc;
      case 0x20cd:
        goto switchD_140003e45_caseD_800720cd;
      case 0x20ce:
        goto switchD_140003e45_caseD_800720ce;
      case 0x20cf:
        goto switchD_140003e45_caseD_800720cf;
      case 0x20d0:
        goto switchD_140003e45_caseD_800720d0;
      case 0x20d1:
        goto switchD_140003e45_caseD_800720d1;
      case 0x20d2:
        goto switchD_140003e45_caseD_800720d2;
      case 0x20d3:
        goto switchD_140003e45_caseD_800720d3;
      case 0x20d4:
        goto switchD_140003e45_caseD_800720d4;
      case 0x20d5:
        goto switchD_140003e45_caseD_800720d5;
      case 0x20d6:
        goto switchD_140003e45_caseD_800720d6;
      case 0x20d7:
        goto switchD_140003e45_caseD_800720d7;
      case 0x20d8:
        goto switchD_140003e45_caseD_800720d8;
      case 0x20d9:
        goto switchD_140003e45_caseD_800720d9;
      case 0x20da:
        goto switchD_140003e45_caseD_800720da;
      case 0x20db:
        goto switchD_140003e45_caseD_800720db;
      case 0x20dc:
        goto switchD_140003e45_caseD_800720dc;
      case 0x20dd:
        goto switchD_140003e45_caseD_800720dd;
      case 0x20de:
        goto switchD_140003e45_caseD_800720de;
      case 0x20df:
        goto switchD_140003e45_caseD_800720df;
      case 0x20e0:
        goto switchD_140003e45_caseD_800720e0;
      case 0x20e1:
        goto switchD_140003e45_caseD_800720e1;
      case 0x20e2:
        goto switchD_140003e45_caseD_800720e2;
      case 0x20e3:
        goto switchD_140003e45_caseD_800720e3;
      case 0x20e4:
        goto switchD_140003e45_caseD_800720e4;
      case 0x20e5:
        goto switchD_140003e45_caseD_800720e5;
      }
    }
  }
  else if (error_code < 0x2329) {
    if (error_code == 9000) goto LAB_14000b8b7;
    switch(error_code) {
    case 0x20e7:
      goto switchD_140003e45_caseD_800720e7;
    case 0x20e8:
      goto switchD_140003e45_caseD_800720e8;
    case 0x20e9:
      goto switchD_140003e45_caseD_800720e9;
    case 0x20ea:
      goto switchD_140003e45_caseD_800720ea;
    case 0x20eb:
      goto switchD_140003e45_caseD_800720eb;
    case 0x20ec:
      goto switchD_140003e45_caseD_800720ec;
    case 0x20ed:
      goto switchD_140003e45_caseD_800720ed;
    case 0x20ee:
      goto switchD_140003e45_caseD_800720ee;
    case 0x20ef:
      goto switchD_140003e45_caseD_800720ef;
    case 0x20f0:
      goto switchD_140003e45_caseD_800720f0;
    case 0x20f1:
      goto switchD_140003e45_caseD_800720f1;
    case 0x20f2:
      goto switchD_140003e45_caseD_800720f2;
    case 0x20f3:
      goto switchD_140003e45_caseD_800720f3;
    case 0x20f4:
      goto switchD_140003e45_caseD_800720f4;
    case 0x20f5:
      goto switchD_140003e45_caseD_800720f5;
    case 0x20f6:
      goto switchD_140003e45_caseD_800720f6;
    case 0x20f7:
      goto switchD_140003e45_caseD_800720f7;
    case 0x20f8:
      goto switchD_140003e45_caseD_800720f8;
    case 0x20f9:
      goto switchD_140003e45_caseD_800720f9;
    case 0x20fa:
      goto switchD_140003e45_caseD_800720fa;
    case 0x20fb:
      goto switchD_140003e45_caseD_800720fb;
    case 0x20fc:
      goto switchD_140003e45_caseD_800720fc;
    case 0x20fd:
      goto switchD_140003e45_caseD_800720fd;
    case 0x20fe:
      goto switchD_140003e45_caseD_800720fe;
    case 0x20ff:
      goto switchD_140003e45_caseD_800720ff;
    case 0x2100:
      goto switchD_140003e45_caseD_80072100;
    case 0x2101:
      goto switchD_140003e45_caseD_80072101;
    case 0x2102:
      goto switchD_140003e45_caseD_80072102;
    case 0x2103:
      goto switchD_140003e45_caseD_80072103;
    case 0x2104:
      goto switchD_140003e45_caseD_80072104;
    case 0x2105:
      goto switchD_140003e45_caseD_80072105;
    case 0x2106:
      goto switchD_140003e45_caseD_80072106;
    case 0x2107:
      goto switchD_140003e45_caseD_80072107;
    case 0x2108:
      goto switchD_140003e45_caseD_80072108;
    case 0x2109:
      goto switchD_140003e45_caseD_80072109;
    case 0x210a:
      goto switchD_140003e45_caseD_8007210a;
    case 0x210b:
      goto switchD_140003e45_caseD_8007210b;
    case 0x210c:
      goto switchD_140003e45_caseD_8007210c;
    case 0x210d:
      goto switchD_140003e45_caseD_8007210d;
    case 0x210e:
      goto switchD_140003e45_caseD_8007210e;
    case 0x210f:
      goto switchD_140003e45_caseD_8007210f;
    case 0x2110:
      goto switchD_140003e45_caseD_80072110;
    case 0x2111:
      goto switchD_140003e45_caseD_80072111;
    case 0x2112:
      goto switchD_140003e45_caseD_80072112;
    case 0x2113:
      goto switchD_140003e45_caseD_80072113;
    case 0x2114:
      goto switchD_140003e45_caseD_80072114;
    case 0x2115:
      goto switchD_140003e45_caseD_80072115;
    case 0x2116:
      goto switchD_140003e45_caseD_80072116;
    case 0x2117:
      goto switchD_140003e45_caseD_80072117;
    case 0x2118:
      goto switchD_140003e45_caseD_80072118;
    case 0x2119:
      goto switchD_140003e45_caseD_80072119;
    case 0x211a:
      goto switchD_140003e45_caseD_8007211a;
    case 0x211b:
      goto switchD_140003e45_caseD_8007211b;
    case 0x211c:
      goto switchD_140003e45_caseD_8007211c;
    case 0x211d:
      goto switchD_140003e45_caseD_8007211d;
    case 0x211e:
      goto switchD_140003e45_caseD_8007211e;
    case 0x211f:
      goto switchD_140003e45_caseD_8007211f;
    case 0x2120:
      goto switchD_140003e45_caseD_80072120;
    case 0x2121:
      goto switchD_140003e45_caseD_80072121;
    case 0x2122:
      goto switchD_140003e45_caseD_80072122;
    case 0x2123:
      goto switchD_140003e45_caseD_80072123;
    case 0x2124:
      goto switchD_140003e45_caseD_80072124;
    case 0x2125:
      goto switchD_140003e45_caseD_80072125;
    case 0x2126:
      goto switchD_140003e45_caseD_80072126;
    case 0x2127:
      goto switchD_140003e45_caseD_80072127;
    case 0x2128:
      goto switchD_140003e45_caseD_80072128;
    case 0x2129:
      goto switchD_140003e45_caseD_80072129;
    case 0x212a:
      goto switchD_140003e45_caseD_8007212a;
    case 0x212b:
      goto switchD_140003e45_caseD_8007212b;
    case 0x212c:
      goto switchD_140003e45_caseD_8007212c;
    case 0x212d:
      goto switchD_140003e45_caseD_8007212d;
    case 0x212e:
      goto switchD_140003e45_caseD_8007212e;
    case 0x212f:
      goto switchD_140003e45_caseD_8007212f;
    case 0x2130:
      goto switchD_140003e45_caseD_80072130;
    case 0x2131:
      goto switchD_140003e45_caseD_80072131;
    case 0x2132:
      goto switchD_140003e45_caseD_80072132;
    case 0x2133:
      goto switchD_140003e45_caseD_80072133;
    case 0x2134:
      goto switchD_140003e45_caseD_80072134;
    case 0x2135:
      goto switchD_140003e45_caseD_80072135;
    case 0x2136:
      goto switchD_140003e45_caseD_80072136;
    case 0x2137:
      goto switchD_140003e45_caseD_80072137;
    case 0x2138:
      goto switchD_140003e45_caseD_80072138;
    case 0x2139:
      goto switchD_140003e45_caseD_80072139;
    case 0x213a:
      goto switchD_140003e45_caseD_8007213a;
    case 0x213b:
      goto switchD_140003e45_caseD_8007213b;
    case 0x213c:
      goto switchD_140003e45_caseD_8007213c;
    case 0x213d:
      goto switchD_140003e45_caseD_8007213d;
    case 0x213e:
      goto switchD_140003e45_caseD_8007213e;
    case 0x213f:
      goto switchD_140003e45_caseD_8007213f;
    case 0x2140:
      goto switchD_140003e45_caseD_80072140;
    case 0x2141:
      goto switchD_140003e45_caseD_80072141;
    case 0x2142:
      goto switchD_140003e45_caseD_80072142;
    case 0x2143:
      goto switchD_140003e45_caseD_80072143;
    case 0x2144:
      goto switchD_140003e45_caseD_80072144;
    case 0x2145:
      goto switchD_140003e45_caseD_80072145;
    case 0x2146:
      goto switchD_140003e45_caseD_80072146;
    case 0x2147:
      goto switchD_140003e45_caseD_80072147;
    case 0x2148:
      goto switchD_140003e45_caseD_80072148;
    case 0x2149:
      goto switchD_140003e45_caseD_80072149;
    case 0x214a:
      goto switchD_140003e45_caseD_8007214a;
    case 0x214b:
      goto switchD_140003e45_caseD_8007214b;
    case 0x214c:
      goto switchD_140003e45_caseD_8007214c;
    case 0x214d:
      goto switchD_140003e45_caseD_8007214d;
    case 0x214e:
      goto switchD_140003e45_caseD_8007214e;
    case 0x214f:
      goto switchD_140003e45_caseD_8007214f;
    case 0x2150:
      goto switchD_140003e45_caseD_80072150;
    case 0x2151:
      goto switchD_140003e45_caseD_80072151;
    case 0x2152:
      goto switchD_140003e45_caseD_80072152;
    case 0x2153:
      goto switchD_140003e45_caseD_80072153;
    case 0x2154:
      goto switchD_140003e45_caseD_80072154;
    case 0x2155:
      goto switchD_140003e45_caseD_80072155;
    case 0x2156:
      goto switchD_140003e45_caseD_80072156;
    case 0x2157:
      goto switchD_140003e45_caseD_80072157;
    case 0x2158:
      goto switchD_140003e45_caseD_80072158;
    case 0x2159:
      goto switchD_140003e45_caseD_80072159;
    case 0x215a:
      goto switchD_140003e45_caseD_8007215a;
    case 0x215b:
      goto switchD_140003e45_caseD_8007215b;
    case 0x215c:
      goto switchD_140003e45_caseD_8007215c;
    case 0x215d:
      goto switchD_140003e45_caseD_8007215d;
    case 0x215e:
      goto switchD_140003e45_caseD_8007215e;
    case 0x215f:
      goto switchD_140003e45_caseD_8007215f;
    case 0x2160:
      goto switchD_140003e45_caseD_80072160;
    case 0x2161:
      goto switchD_140003e45_caseD_80072161;
    case 0x2162:
      goto switchD_140003e45_caseD_80072162;
    case 0x2163:
      goto switchD_140003e45_caseD_80072163;
    case 0x2164:
      goto switchD_140003e45_caseD_80072164;
    case 0x2165:
      goto switchD_140003e45_caseD_80072165;
    case 0x2166:
      goto switchD_140003e45_caseD_80072166;
    case 0x2167:
      goto switchD_140003e45_caseD_80072167;
    case 0x2168:
      goto switchD_140003e45_caseD_80072168;
    case 0x2169:
      goto switchD_140003e45_caseD_80072169;
    case 0x216a:
      goto switchD_140003e45_caseD_8007216a;
    case 0x216b:
      goto switchD_140003e45_caseD_8007216b;
    case 0x216c:
      goto switchD_140003e45_caseD_8007216c;
    case 0x216d:
      goto switchD_140003e45_caseD_8007216d;
    case 0x216e:
      goto switchD_140003e45_caseD_8007216e;
    case 0x216f:
      goto switchD_140003e45_caseD_8007216f;
    case 0x2170:
      goto switchD_140003e45_caseD_80072170;
    case 0x2171:
      goto switchD_140003e45_caseD_80072171;
    case 0x2172:
      goto switchD_140003e45_caseD_80072172;
    case 0x2173:
      goto switchD_140003e45_caseD_80072173;
    case 0x2174:
      goto switchD_140003e45_caseD_80072174;
    case 0x2175:
      goto switchD_140003e45_caseD_80072175;
    case 0x2176:
      goto switchD_140003e45_caseD_80072176;
    case 0x2177:
      goto switchD_140003e45_caseD_80072177;
    case 0x2178:
      goto switchD_140003e45_caseD_80072178;
    case 0x2179:
      goto switchD_140003e45_caseD_80072179;
    case 0x217a:
      goto switchD_140003e45_caseD_8007217a;
    case 0x217b:
      goto switchD_140003e45_caseD_8007217b;
    case 0x217c:
      goto switchD_140003e45_caseD_8007217c;
    case 0x217d:
      goto switchD_140003e45_caseD_8007217d;
    case 0x217e:
      goto switchD_140003e45_caseD_8007217e;
    case 0x217f:
      goto switchD_140003e45_caseD_8007217f;
    case 0x2180:
      goto switchD_140003e45_caseD_80072180;
    case 0x2181:
      goto switchD_140003e45_caseD_80072181;
    case 0x2182:
      goto switchD_140003e45_caseD_80072182;
    case 0x2183:
      goto switchD_140003e45_caseD_80072183;
    case 0x2184:
      goto switchD_140003e45_caseD_80072184;
    case 0x2185:
      goto switchD_140003e45_caseD_80072185;
    case 0x2186:
      goto switchD_140003e45_caseD_80072186;
    case 0x2187:
      goto switchD_140003e45_caseD_80072187;
    case 0x2188:
      goto switchD_140003e45_caseD_80072188;
    case 0x2189:
      goto switchD_140003e45_caseD_80072189;
    case 0x218a:
      goto switchD_14000b31d_caseD_218a;
    case 0x218b:
      goto switchD_140003e79_caseD_8007218b;
    case 0x218c:
      goto switchD_140003e79_caseD_8007218c;
    case 0x218d:
      goto switchD_140003e79_caseD_8007218d;
    case 0x218e:
      goto switchD_140003e79_caseD_8007218e;
    case 0x218f:
      goto switchD_140003e79_caseD_8007218f;
    case 0x2190:
      goto switchD_140003e79_caseD_80072190;
    case 0x2191:
      goto switchD_140003e79_caseD_80072191;
    case 0x2192:
      goto switchD_140003e79_caseD_80072192;
    case 0x2193:
      goto switchD_140003e79_caseD_80072193;
    case 0x2194:
      goto switchD_140003e79_caseD_80072194;
    case 0x2195:
      goto switchD_140003e79_caseD_80072195;
    case 0x2196:
      goto switchD_140003e79_caseD_80072196;
    case 0x2197:
      goto switchD_140003e79_caseD_80072197;
    case 0x2198:
      goto switchD_140003e79_caseD_80072198;
    case 0x2199:
      goto switchD_140003e79_caseD_80072199;
    }
  }
  else if (error_code < 0x251d) {
    if (error_code == 0x251c) goto LAB_14000b98f;
    if (error_code < 0x2330) {
      if (error_code == 0x232f) goto switchD_140003ead_caseD_8007232f;
      if (error_code == 0x2329) goto switchD_140003ead_caseD_80072329;
      if (error_code == 0x232a) goto switchD_140003ead_caseD_8007232a;
      if (error_code == 0x232b) goto switchD_140003ead_caseD_8007232b;
      if (error_code == 0x232c) goto switchD_140003ead_caseD_8007232c;
      if (error_code == 0x232d) goto switchD_140003ead_caseD_8007232d;
      if (error_code == 0x232e) goto switchD_140003ead_caseD_8007232e;
    }
    else {
      if (error_code == 0x2330) goto switchD_140003ead_caseD_80072330;
      if (error_code == 0x2331) goto switchD_140003ead_caseD_80072331;
      if (error_code == 0x2332) goto switchD_140003ead_caseD_80072332;
      if (error_code == 0x2338) goto switchD_140003ead_caseD_80072338;
      if (error_code == 0x2339) goto switchD_140003ead_caseD_80072339;
      if (error_code == 0x233a) goto switchD_140003ead_caseD_8007233a;
    }
  }
  else if (error_code < 0x361e) {
    if (error_code == 0x361d) {
switchD_140004457_caseD_8007361d:
      return "ERROR_IPSEC_IKE_FAILSSPINIT";  // ERROR_IPSEC_IKE_FAILSSPINIT
    }
    if (error_code < 0x276c) {
      if (error_code == 0x276b) {
switchD_140004359_caseD_8007276b:
        return "WSASYSNOTREADY";  // WSASYSNOTREADY
      }
      if (error_code < 0x25f6) {
        if (error_code == 0x25f5) {
LAB_14000bd4a:
          return "DNS_ERROR_DS_UNAVAILABLE";  // DNS_ERROR_DS_UNAVAILABLE
        }
        if (error_code < 0x2590) {
          if (error_code == 0x258f) {
switchD_14000401c_caseD_8007258f:
            return "DNS_ERROR_WINS_INIT_FAILED";  // DNS_ERROR_WINS_INIT_FAILED
          }
          if (error_code < 0x2581) {
            if (error_code == 0x2580) {
LAB_14000bac9:
              return "DNS_ERROR_ZONE_BASE";  // DNS_ERROR_ZONE_BASE
            }
            if (error_code < 0x2551) {
              if (error_code == 0x2550) {
LAB_14000ba63:
                return "DNS_ERROR_INVALID_IP_ADDRESS";  // DNS_ERROR_INVALID_IP_ADDRESS
              }
              if (error_code == 0x251d) goto LAB_14000ba5b;
              if (error_code == 0x251e) goto LAB_14000ba53;
              if (error_code == 0x251f) goto LAB_14000ba4b;
              if (error_code == 0x2520) goto LAB_14000ba43;
              if (error_code == 0x2521) goto LAB_14000ba3b;
              if (error_code == 0x254e) goto LAB_14000ba33;
              if (error_code == 0x254f) goto LAB_14000ba2b;
            }
            else {
              if (error_code == 0x2551) {
LAB_140003f89:
                return "DNS_ERROR_INVALID_PROPERTY";  // DNS_ERROR_INVALID_PROPERTY
              }
              if (error_code == 0x2552) goto LAB_14000bac1;
              if (error_code == 0x2553) goto LAB_14000bab9;
              if (error_code == 0x2554) goto LAB_14000bab1;
              if (error_code == 0x2555) goto LAB_14000baa9;
              if (error_code == 0x2556) goto LAB_14000baa1;
              if (error_code == 0x2557) goto LAB_14000ba99;
            }
          }
          else if (error_code < 0x2589) {
            if (error_code == 0x2588) goto switchD_14000401c_caseD_80072588;
            if (error_code == 0x2581) {
LAB_14000bb32:
              return "DNS_ERROR_ZONE_DOES_NOT_EXIST";  // DNS_ERROR_ZONE_DOES_NOT_EXIST
            }
            if (error_code == 0x2582) {
LAB_140003ff1:
              return "DNS_ERROR_NO_ZONE_INFO";  // DNS_ERROR_NO_ZONE_INFO
            }
            if (error_code == 0x2583) goto LAB_14000bb2a;
            if (error_code == 0x2584) goto switchD_14000401c_caseD_80072584;
            if (error_code == 0x2585) goto switchD_14000401c_caseD_80072585;
            if (error_code == 0x2586) goto switchD_14000401c_caseD_80072586;
            if (error_code == 0x2587) goto switchD_14000401c_caseD_80072587;
          }
          else {
            if (error_code == 0x2589) goto switchD_14000401c_caseD_80072589;
            if (error_code == 0x258a) goto switchD_14000401c_caseD_8007258a;
            if (error_code == 0x258b) goto switchD_14000401c_caseD_8007258b;
            if (error_code == 0x258c) goto switchD_14000401c_caseD_8007258c;
            if (error_code == 0x258d) goto switchD_14000401c_caseD_8007258d;
            if (error_code == 0x258e) goto switchD_14000401c_caseD_8007258e;
          }
        }
        else if (error_code < 0x25e7) {
          if (error_code == 0x25e6) {
LAB_14000bc7c:
            return "DNS_ERROR_RECORD_FORMAT";  // DNS_ERROR_RECORD_FORMAT
          }
          if (error_code < 0x25b4) {
            if (error_code == 0x25b3) {
LAB_14000bc1f:
              return "DNS_ERROR_PRIMARY_REQUIRES_DATAFILE";  // DNS_ERROR_PRIMARY_REQUIRES_DATAFILE
            }
            if (error_code == 0x2590) goto switchD_14000401c_caseD_80072590;
            if (error_code == 0x2591) goto switchD_14000401c_caseD_80072591;
            if (error_code == 0x2592) goto switchD_14000401c_caseD_80072592;
            if (error_code == 0x2593) goto switchD_14000401c_caseD_80072593;
            if (error_code == 0x2594) goto switchD_14000401c_caseD_80072594;
            if (error_code == 0x2595) goto LAB_14000bbef;
            if (error_code == 0x25b2) goto LAB_14000bbe7;
          }
          else {
            if (error_code == 0x25b4) {
LAB_14000bc74:
              return "DNS_ERROR_INVALID_DATAFILE_NAME";  // DNS_ERROR_INVALID_DATAFILE_NAME
            }
            if (error_code == 0x25b5) {
LAB_14000bc6c:
              return "DNS_ERROR_DATAFILE_OPEN_FAILURE";  // DNS_ERROR_DATAFILE_OPEN_FAILURE
            }
            if (error_code == 0x25b6) {
LAB_14000bc64:
              return "DNS_ERROR_FILE_WRITEBACK_FAILED";  // DNS_ERROR_FILE_WRITEBACK_FAILED
            }
            if (error_code == 0x25b7) {
LAB_14000bc5c:
              return "DNS_ERROR_DATAFILE_PARSING";  // DNS_ERROR_DATAFILE_PARSING
            }
            if (error_code == 0x25e4) {
LAB_14000bc54:
              return "DNS_ERROR_DATABASE_BASE";  // DNS_ERROR_DATABASE_BASE
            }
            if (error_code == 0x25e5) {
LAB_14000bc4c:
              return "DNS_ERROR_RECORD_DOES_NOT_EXIST";  // DNS_ERROR_RECORD_DOES_NOT_EXIST
            }
          }
        }
        else if (error_code < 0x25ef) {
          if (error_code == 0x25ee) {
LAB_140004105:
            return "DNS_ERROR_RECORD_ONLY_AT_ZONE_ROOT";  // DNS_ERROR_RECORD_ONLY_AT_ZONE_ROOT
          }
          if (error_code == 0x25e7) goto LAB_14000bced;
          if (error_code == 0x25e8) goto LAB_14000bce5;
          if (error_code == 0x25e9) goto LAB_14000bcdd;
          if (error_code == 0x25ea) goto LAB_14000bcd5;
          if (error_code == 0x25eb) goto LAB_14000bccd;
          if (error_code == 0x25ec) goto LAB_14000bcc5;
          if (error_code == 0x25ed) goto LAB_14000bcbd;
        }
        else {
          if (error_code == 0x25ef) goto LAB_14000bd42;
          if (error_code == 0x25f0) goto LAB_14000bd3a;
          if (error_code == 0x25f1) goto LAB_14000bd32;
          if (error_code == 0x25f2) goto LAB_14000bd2a;
          if (error_code == 0x25f3) goto LAB_14000bd22;
          if (error_code == 0x25f4) goto LAB_14000bd1a;
        }
      }
      else if (error_code < 0x273b) {
        if (error_code == 0x273a) {
LAB_14000bf15:
          return "WSAENOPROTOOPT";  // WSAENOPROTOOPT
        }
        if (error_code < 0x26b1) {
          if (error_code == 0x26b0) {
LAB_14000be47:
            return "DNS_ERROR_DP_ALREADY_ENLISTED";  // DNS_ERROR_DP_ALREADY_ENLISTED
          }
          if (error_code < 0x264a) {
            if (error_code == 0x2649) {
LAB_14000bde1:
              return "DNS_STATUS_CONTINUE_NEEDED";  // DNS_STATUS_CONTINUE_NEEDED
            }
            if (error_code == 0x25f6) {
LAB_14000bdd9:
              return "DNS_ERROR_DS_ZONE_ALREADY_EXISTS";  // DNS_ERROR_DS_ZONE_ALREADY_EXISTS
            }
            if (error_code == 0x25f7) {
LAB_14000417c:
              return "DNS_ERROR_NO_BOOTFILE_IF_DS_ZONE";  // DNS_ERROR_NO_BOOTFILE_IF_DS_ZONE
            }
            if (error_code == 0x2616) goto LAB_14000bdd1;
            if (error_code == 0x2617) goto LAB_14000bdc9;
            if (error_code == 0x2618) goto LAB_14000bdc1;
            if (error_code == 0x2619) goto LAB_14000bdb9;
            if (error_code == 0x2648) goto LAB_14000bdb1;
          }
          else {
            if (error_code == 0x267a) {
LAB_14000be3f:
              return "DNS_ERROR_SETUP_BASE";  // DNS_ERROR_SETUP_BASE
            }
            if (error_code == 0x267b) {
LAB_14000be37:
              return "DNS_ERROR_NO_TCPIP";  // DNS_ERROR_NO_TCPIP
            }
            if (error_code == 0x267c) {
LAB_1400041e4:
              return "DNS_ERROR_NO_DNS_SERVERS";  // DNS_ERROR_NO_DNS_SERVERS
            }
            if (error_code == 0x26ac) goto LAB_14000be2f;
            if (error_code == 0x26ad) goto LAB_14000be27;
            if (error_code == 0x26ae) goto LAB_14000be1f;
            if (error_code == 0x26af) goto LAB_14000be17;
          }
        }
        else if (error_code < 0x2734) {
          if (error_code == 0x2733) {
LAB_14000beb8:
            return "WSAEWOULDBLOCK";  // WSAEWOULDBLOCK
          }
          if (error_code == 10000) {
LAB_14000beb0:
            return "WSABASEERR";  // WSABASEERR
          }
          if (error_code == 0x2714) {
LAB_14000bea8:
            return "WSAEINTR";  // WSAEINTR
          }
          if (error_code == 0x2719) {
LAB_14000bea0:
            return "WSAEBADF";  // WSAEBADF
          }
          if (error_code == 0x271d) {
LAB_14000be98:
            return "WSAEACCES";  // WSAEACCES
          }
          if (error_code == 0x271e) {
LAB_14000428d:
            return "WSAEFAULT";  // WSAEFAULT
          }
          if (error_code == 0x2726) goto LAB_14000be90;
          if (error_code == 0x2728) goto LAB_14000be88;
        }
        else {
          if (error_code == 0x2734) {
LAB_14000bf0d:
            return "WSAEINPROGRESS";  // WSAEINPROGRESS
          }
          if (error_code == 0x2735) {
LAB_14000bf05:
            return "WSAEALREADY";  // WSAEALREADY
          }
          if (error_code == 0x2736) {
LAB_14000befd:
            return "WSAENOTSOCK";  // WSAENOTSOCK
          }
          if (error_code == 0x2737) {
LAB_14000bef5:
            return "WSAEDESTADDRREQ";  // WSAEDESTADDRREQ
          }
          if (error_code == 0x2738) {
LAB_14000beed:
            return "WSAEMSGSIZE";  // WSAEMSGSIZE
          }
          if (error_code == 0x2739) {
LAB_14000bee5:
            return "WSAEPROTOTYPE";  // WSAEPROTOTYPE
          }
        }
      }
      else {
        switch(error_code) {
        case 0x273b:
switchD_14000431d_caseD_8007273b:
          return "WSAEPROTONOSUPPORT";  // WSAEPROTONOSUPPORT
        case 0x273c:
switchD_14000431d_caseD_8007273c:
          return "WSAESOCKTNOSUPPORT";  // WSAESOCKTNOSUPPORT
        case 0x273d:
switchD_14000431d_caseD_8007273d:
          return "WSAEOPNOTSUPP";  // WSAEOPNOTSUPP
        case 0x273e:
switchD_14000431d_caseD_8007273e:
          return "WSAEPFNOSUPPORT";  // WSAEPFNOSUPPORT
        case 0x273f:
switchD_14000431d_caseD_8007273f:
          return "WSAEAFNOSUPPORT";  // WSAEAFNOSUPPORT
        case 0x2740:
switchD_14000431d_caseD_80072740:
          return "WSAEADDRINUSE";  // WSAEADDRINUSE
        case 0x2741:
switchD_14000431d_caseD_80072741:
          return "WSAEADDRNOTAVAIL";  // WSAEADDRNOTAVAIL
        case 0x2742:
switchD_14000431d_caseD_80072742:
          return "WSAENETDOWN";  // WSAENETDOWN
        case 0x2743:
switchD_14000431d_caseD_80072743:
          return "WSAENETUNREACH";  // WSAENETUNREACH
        case 0x2744:
switchD_14000431d_caseD_80072744:
          return "WSAENETRESET";  // WSAENETRESET
        case 0x2745:
switchD_14000431d_caseD_80072745:
          return "WSAECONNABORTED";  // WSAECONNABORTED
        case 0x2746:
switchD_14000431d_caseD_80072746:
          return "WSAECONNRESET";  // WSAECONNRESET
        case 0x2747:
switchD_14000431d_caseD_80072747:
          return "WSAENOBUFS";  // WSAENOBUFS
        case 0x2748:
switchD_14000431d_caseD_80072748:
          return "WSAEISCONN";  // WSAEISCONN
        case 0x2749:
switchD_14000431d_caseD_80072749:
          return "WSAENOTCONN";  // WSAENOTCONN
        case 0x274a:
switchD_14000431d_caseD_8007274a:
          return "WSAESHUTDOWN";  // WSAESHUTDOWN
        case 0x274b:
switchD_14000431d_caseD_8007274b:
          return "WSAETOOMANYREFS";  // WSAETOOMANYREFS
        case 0x274c:
          goto switchD_14000bf40_caseD_274c;
        case 0x274d:
switchD_140004359_caseD_8007274d:
          return "WSAECONNREFUSED";  // WSAECONNREFUSED
        case 0x274e:
switchD_140004359_caseD_8007274e:
          return "WSAELOOP";  // WSAELOOP
        case 0x274f:
switchD_140004359_caseD_8007274f:
          return "WSAENAMETOOLONG";  // WSAENAMETOOLONG
        case 0x2750:
switchD_140004359_caseD_80072750:
          return "WSAEHOSTDOWN";  // WSAEHOSTDOWN
        case 0x2751:
switchD_140004359_caseD_80072751:
          return "WSAEHOSTUNREACH";  // WSAEHOSTUNREACH
        case 0x2752:
switchD_140004359_caseD_80072752:
          return "WSAENOTEMPTY";  // WSAENOTEMPTY
        case 0x2753:
switchD_140004359_caseD_80072753:
          return "WSAEPROCLIM";  // WSAEPROCLIM
        case 0x2754:
switchD_140004359_caseD_80072754:
          return "WSAEUSERS";  // WSAEUSERS
        case 0x2755:
switchD_140004359_caseD_80072755:
          return "WSAEDQUOT";  // WSAEDQUOT
        case 0x2756:
switchD_140004359_caseD_80072756:
          return "WSAESTALE";  // WSAESTALE
        case 0x2757:
switchD_140004359_caseD_80072757:
          return "WSAEREMOTE";  // WSAEREMOTE
        }
      }
    }
    else if (error_code < 0x32d8) {
      if (error_code == 0x32d7) {
switchD_140004426_caseD_800732d7:
        return "ERROR_IPSEC_DEFAULT_QM_POLICY_NOT_FOUND";  // ERROR_IPSEC_DEFAULT_QM_POLICY_NOT_FOUND
      }
      if (error_code < 0x2b0a) {
        if (error_code == 0x2b09) goto switchD_1400043f2_caseD_80072b09;
        if (error_code < 0x2afb) {
          if (error_code == 0x2afa) goto LAB_14000c145;
          if (error_code < 0x277b) {
            if (error_code == 0x277a) goto switchD_140004359_caseD_8007277a;
            if (error_code == 0x276c) goto switchD_140004359_caseD_8007276c;
            if (error_code == 0x276d) goto switchD_140004359_caseD_8007276d;
            if (error_code == 0x2775) goto switchD_140004359_caseD_80072775;
            if (error_code == 0x2776) goto switchD_140004359_caseD_80072776;
            if (error_code == 0x2777) goto switchD_140004359_caseD_80072777;
            if (error_code == 0x2778) goto switchD_140004359_caseD_80072778;
            if (error_code == 0x2779) goto switchD_140004359_caseD_80072779;
          }
          else {
            if (error_code == 0x277b) goto switchD_140004359_caseD_8007277b;
            if (error_code == 0x277c) goto switchD_140004359_caseD_8007277c;
            if (error_code == 0x277d) goto switchD_140004359_caseD_8007277d;
            if (error_code == 0x277e) goto switchD_140004359_caseD_8007277e;
            if (error_code == 0x277f) goto switchD_140004359_caseD_8007277f;
            if (error_code == 0x2780) goto switchD_140004359_caseD_80072780;
            if (error_code == 0x2af9) goto LAB_14000c10d;
          }
        }
        else if (error_code < 0x2b03) {
          if (error_code == 0x2b02) goto LAB_14000c1ba;
          if (error_code == 0x2afb) goto LAB_14000c1b2;
          if (error_code == 0x2afc) goto LAB_14000c1aa;
          if (error_code == 0x2afd) goto LAB_14000c1a2;
          if (error_code == 0x2afe) goto LAB_14000c19a;
          if (error_code == 0x2aff) goto LAB_14000c192;
          if (error_code == 0x2b00) goto LAB_14000c18a;
          if (error_code == 0x2b01) goto LAB_14000c182;
        }
        else {
          if (error_code == 0x2b03) goto switchD_1400043f2_caseD_80072b03;
          if (error_code == 0x2b04) goto switchD_1400043f2_caseD_80072b04;
          if (error_code == 0x2b05) goto switchD_1400043f2_caseD_80072b05;
          if (error_code == 0x2b06) goto switchD_1400043f2_caseD_80072b06;
          if (error_code == 0x2b07) goto switchD_1400043f2_caseD_80072b07;
          if (error_code == 0x2b08) goto switchD_1400043f2_caseD_80072b08;
        }
      }
      else if (error_code < 0x32c9) {
        if (error_code == 13000) goto LAB_14000c2fc;
        if (error_code < 0x2b12) {
          if (error_code == 0x2b11) goto switchD_1400043f2_caseD_80072b11;
          if (error_code == 0x2b0a) goto switchD_1400043f2_caseD_80072b0a;
          if (error_code == 0x2b0b) goto switchD_1400043f2_caseD_80072b0b;
          if (error_code == 0x2b0c) goto switchD_1400043f2_caseD_80072b0c;
          if (error_code == 0x2b0d) goto switchD_1400043f2_caseD_80072b0d;
          if (error_code == 0x2b0e) goto switchD_1400043f2_caseD_80072b0e;
          if (error_code == 0x2b0f) goto switchD_1400043f2_caseD_80072b0f;
          if (error_code == 0x2b10) goto switchD_1400043f2_caseD_80072b10;
        }
        else {
          if (error_code == 0x2b12) goto switchD_1400043f2_caseD_80072b12;
          if (error_code == 0x2b13) goto switchD_1400043f2_caseD_80072b13;
          if (error_code == 0x2b14) goto switchD_1400043f2_caseD_80072b14;
          if (error_code == 0x2b15) goto switchD_1400043f2_caseD_80072b15;
          if (error_code == 0x2b16) goto switchD_1400043f2_caseD_80072b16;
          if (error_code == 0x2b17) goto switchD_1400043f2_caseD_80072b17;
        }
      }
      else if (error_code < 0x32d1) {
        if (error_code == 0x32d0) goto switchD_140004426_caseD_800732d0;
        if (error_code == 0x32c9) goto switchD_140004426_caseD_800732c9;
        if (error_code == 0x32ca) goto switchD_140004426_caseD_800732ca;
        if (error_code == 0x32cb) goto switchD_140004426_caseD_800732cb;
        if (error_code == 0x32cc) goto switchD_140004426_caseD_800732cc;
        if (error_code == 0x32cd) goto switchD_140004426_caseD_800732cd;
        if (error_code == 0x32ce) goto switchD_140004426_caseD_800732ce;
        if (error_code == 0x32cf) goto switchD_140004426_caseD_800732cf;
      }
      else {
        if (error_code == 0x32d1) goto switchD_140004426_caseD_800732d1;
        if (error_code == 0x32d2) goto switchD_140004426_caseD_800732d2;
        if (error_code == 0x32d3) goto switchD_140004426_caseD_800732d3;
        if (error_code == 0x32d4) goto switchD_140004426_caseD_800732d4;
        if (error_code == 0x32d5) goto switchD_140004426_caseD_800732d5;
        if (error_code == 0x32d6) goto switchD_140004426_caseD_800732d6;
      }
    }
    else if (error_code < 0x35ff) {
      if (error_code == 0x35fe) goto switchD_140004457_caseD_800735fe;
      if (error_code < 0x35ef) {
        if (error_code == 0x35ee) goto switchD_140004457_caseD_800735ee;
        if (error_code < 0x32e0) {
          if (error_code == 0x32df) goto switchD_140004426_caseD_800732df;
          if (error_code == 0x32d8) goto switchD_140004426_caseD_800732d8;
          if (error_code == 0x32d9) goto switchD_140004426_caseD_800732d9;
          if (error_code == 0x32da) goto switchD_140004426_caseD_800732da;
          if (error_code == 0x32db) goto switchD_140004426_caseD_800732db;
          if (error_code == 0x32dc) goto switchD_140004426_caseD_800732dc;
          if (error_code == 0x32dd) goto switchD_140004426_caseD_800732dd;
          if (error_code == 0x32de) goto switchD_140004426_caseD_800732de;
        }
        else {
          if (error_code == 0x35e8) goto LAB_14000c4be;
          if (error_code == 0x35e9) goto switchD_140004457_caseD_800735e9;
          if (error_code == 0x35ea) goto switchD_140004457_caseD_800735ea;
          if (error_code == 0x35eb) goto switchD_140004457_caseD_800735eb;
          if (error_code == 0x35ec) goto switchD_140004457_caseD_800735ec;
          if (error_code == 0x35ed) goto switchD_140004457_caseD_800735ed;
        }
      }
      else if (error_code < 0x35f7) {
        if (error_code == 0x35f6) goto switchD_140004457_caseD_800735f6;
        if (error_code == 0x35ef) goto switchD_140004457_caseD_800735ef;
        if (error_code == 0x35f0) goto switchD_140004457_caseD_800735f0;
        if (error_code == 0x35f1) goto switchD_140004457_caseD_800735f1;
        if (error_code == 0x35f2) goto switchD_140004457_caseD_800735f2;
        if (error_code == 0x35f3) goto switchD_140004457_caseD_800735f3;
        if (error_code == 0x35f4) goto switchD_140004457_caseD_800735f4;
        if (error_code == 0x35f5) goto switchD_140004457_caseD_800735f5;
      }
      else {
        if (error_code == 0x35f7) goto switchD_140004457_caseD_800735f7;
        if (error_code == 0x35f8) goto switchD_140004457_caseD_800735f8;
        if (error_code == 0x35f9) goto switchD_140004457_caseD_800735f9;
        if (error_code == 0x35fa) goto switchD_140004457_caseD_800735fa;
        if (error_code == 0x35fb) goto switchD_140004457_caseD_800735fb;
        if (error_code == 0x35fc) goto switchD_140004457_caseD_800735fc;
      }
    }
    else {
      switch(error_code) {
      case 0x3600:
        goto switchD_140004457_caseD_80073600;
      case 0x3601:
        goto switchD_140004457_caseD_80073601;
      case 0x3602:
        goto switchD_140004457_caseD_80073602;
      case 0x3603:
        goto switchD_140004457_caseD_80073603;
      case 0x3604:
        goto switchD_140004457_caseD_80073604;
      case 0x3605:
        goto switchD_140004457_caseD_80073605;
      case 0x3606:
        goto switchD_140004457_caseD_80073606;
      case 0x3607:
        goto switchD_140004457_caseD_80073607;
      case 0x3608:
        goto switchD_140004457_caseD_80073608;
      case 0x3609:
        goto switchD_140004457_caseD_80073609;
      case 0x360a:
        goto switchD_140004457_caseD_8007360a;
      case 0x360b:
        goto switchD_140004457_caseD_8007360b;
      case 0x360c:
        goto switchD_140004457_caseD_8007360c;
      case 0x360d:
        goto switchD_140004457_caseD_8007360d;
      case 0x360e:
        goto switchD_140004457_caseD_8007360e;
      case 0x360f:
        goto switchD_140004457_caseD_8007360f;
      case 0x3610:
        goto switchD_140004457_caseD_80073610;
      case 0x3611:
        goto switchD_140004457_caseD_80073611;
      case 0x3612:
        goto switchD_140004457_caseD_80073612;
      case 0x3613:
        goto switchD_140004457_caseD_80073613;
      case 0x3614:
        goto switchD_140004457_caseD_80073614;
      case 0x3615:
        goto switchD_140004457_caseD_80073615;
      case 0x3616:
        goto switchD_140004457_caseD_80073616;
      case 0x3617:
        goto switchD_140004457_caseD_80073617;
      case 0x3618:
        goto switchD_140004457_caseD_80073618;
      case 0x3619:
        goto switchD_140004457_caseD_80073619;
      case 0x361a:
        goto switchD_140004457_caseD_8007361a;
      case 0x361b:
        goto switchD_140004457_caseD_8007361b;
      case 0x361c:
        goto switchD_140004457_caseD_8007361c;
      }
    }
  }
  else if (error_code < 0x364a) {
    if (error_code == 0x3649) {
switchD_140004457_caseD_80073649:
      return "ERROR_IPSEC_IKE_NEG_STATUS_END";  // ERROR_IPSEC_IKE_NEG_STATUS_END
    }
    switch(error_code) {
    case 0x361e:
switchD_140004457_caseD_8007361e:
      return "ERROR_IPSEC_IKE_FAILQUERYSSP";  // ERROR_IPSEC_IKE_FAILQUERYSSP
    case 0x361f:
switchD_140004457_caseD_8007361f:
      return "ERROR_IPSEC_IKE_SRVACQFAIL";  // ERROR_IPSEC_IKE_SRVACQFAIL
    case 0x3620:
switchD_140004457_caseD_80073620:
      return "ERROR_IPSEC_IKE_SRVQUERYCRED";  // ERROR_IPSEC_IKE_SRVQUERYCRED
    case 0x3621:
switchD_140004457_caseD_80073621:
      return "ERROR_IPSEC_IKE_GETSPIFAIL";  // ERROR_IPSEC_IKE_GETSPIFAIL
    case 0x3622:
switchD_140004457_caseD_80073622:
      return "ERROR_IPSEC_IKE_INVALID_FILTER";  // ERROR_IPSEC_IKE_INVALID_FILTER
    case 0x3623:
switchD_140004457_caseD_80073623:
      return "ERROR_IPSEC_IKE_OUT_OF_MEMORY";  // ERROR_IPSEC_IKE_OUT_OF_MEMORY
    case 0x3624:
switchD_140004457_caseD_80073624:
      return "ERROR_IPSEC_IKE_ADD_UPDATE_KEY_FAILED";  // ERROR_IPSEC_IKE_ADD_UPDATE_KEY_FAILED
    case 0x3625:
switchD_140004457_caseD_80073625:
      return "ERROR_IPSEC_IKE_INVALID_POLICY";  // ERROR_IPSEC_IKE_INVALID_POLICY
    case 0x3626:
switchD_140004457_caseD_80073626:
      return "ERROR_IPSEC_IKE_UNKNOWN_DOI";  // ERROR_IPSEC_IKE_UNKNOWN_DOI
    case 0x3627:
switchD_140004457_caseD_80073627:
      return "ERROR_IPSEC_IKE_INVALID_SITUATION";  // ERROR_IPSEC_IKE_INVALID_SITUATION
    case 0x3628:
switchD_140004457_caseD_80073628:
      return "ERROR_IPSEC_IKE_DH_FAILURE";  // ERROR_IPSEC_IKE_DH_FAILURE
    case 0x3629:
switchD_140004457_caseD_80073629:
      return "ERROR_IPSEC_IKE_INVALID_GROUP";  // ERROR_IPSEC_IKE_INVALID_GROUP
    case 0x362a:
switchD_140004457_caseD_8007362a:
      return "ERROR_IPSEC_IKE_ENCRYPT";  // ERROR_IPSEC_IKE_ENCRYPT
    case 0x362b:
switchD_140004457_caseD_8007362b:
      return "ERROR_IPSEC_IKE_DECRYPT";  // ERROR_IPSEC_IKE_DECRYPT
    case 0x362c:
switchD_140004457_caseD_8007362c:
      return "ERROR_IPSEC_IKE_POLICY_MATCH";  // ERROR_IPSEC_IKE_POLICY_MATCH
    case 0x362d:
switchD_140004457_caseD_8007362d:
      return "ERROR_IPSEC_IKE_UNSUPPORTED_ID";  // ERROR_IPSEC_IKE_UNSUPPORTED_ID
    case 0x362e:
switchD_140004457_caseD_8007362e:
      return "ERROR_IPSEC_IKE_INVALID_HASH";  // ERROR_IPSEC_IKE_INVALID_HASH
    case 0x362f:
switchD_140004457_caseD_8007362f:
      return "ERROR_IPSEC_IKE_INVALID_HASH_ALG";  // ERROR_IPSEC_IKE_INVALID_HASH_ALG
    case 0x3630:
switchD_140004457_caseD_80073630:
      return "ERROR_IPSEC_IKE_INVALID_HASH_SIZE";  // ERROR_IPSEC_IKE_INVALID_HASH_SIZE
    case 0x3631:
switchD_140004457_caseD_80073631:
      return "ERROR_IPSEC_IKE_INVALID_ENCRYPT_ALG";  // ERROR_IPSEC_IKE_INVALID_ENCRYPT_ALG
    case 0x3632:
switchD_140004457_caseD_80073632:
      return "ERROR_IPSEC_IKE_INVALID_AUTH_ALG";  // ERROR_IPSEC_IKE_INVALID_AUTH_ALG
    case 0x3633:
switchD_140004457_caseD_80073633:
      return "ERROR_IPSEC_IKE_INVALID_SIG";  // ERROR_IPSEC_IKE_INVALID_SIG
    case 0x3634:
switchD_140004457_caseD_80073634:
      return "ERROR_IPSEC_IKE_LOAD_FAILED";  // ERROR_IPSEC_IKE_LOAD_FAILED
    case 0x3635:
switchD_140004457_caseD_80073635:
      return "ERROR_IPSEC_IKE_RPC_DELETE";  // ERROR_IPSEC_IKE_RPC_DELETE
    case 0x3636:
switchD_140004457_caseD_80073636:
      return "ERROR_IPSEC_IKE_BENIGN_REINIT";  // ERROR_IPSEC_IKE_BENIGN_REINIT
    case 0x3637:
switchD_140004457_caseD_80073637:
      return "ERROR_IPSEC_IKE_INVALID_RESPONDER_LIFETIME_NOTIFY";  // ERROR_IPSEC_IKE_INVALID_RESPONDER_LIFETIME_NOTIFY
    case 0x3639:
switchD_140004457_caseD_80073639:
      return "ERROR_IPSEC_IKE_INVALID_CERT_KEYLEN";  // ERROR_IPSEC_IKE_INVALID_CERT_KEYLEN
    case 0x363a:
switchD_140004457_caseD_8007363a:
      return "ERROR_IPSEC_IKE_MM_LIMIT";  // ERROR_IPSEC_IKE_MM_LIMIT
    case 0x363b:
switchD_140004457_caseD_8007363b:
      return "ERROR_IPSEC_IKE_NEGOTIATION_DISABLED";  // ERROR_IPSEC_IKE_NEGOTIATION_DISABLED
    }
  }
  else if (error_code < 0x30201) {
    if (error_code == 0x30200) {
      return "STG_S_CONVERTED";  // STG_S_CONVERTED
    }
    switch(error_code) {
    case 14000:
switchD_140004457_caseD_800736b0:
      return "ERROR_SXS_SECTION_NOT_FOUND";  // ERROR_SXS_SECTION_NOT_FOUND
    case 0x36b1:
switchD_140004457_caseD_800736b1:
      return "ERROR_SXS_CANT_GEN_ACTCTX";  // ERROR_SXS_CANT_GEN_ACTCTX
    case 0x36b2:
switchD_140004457_caseD_800736b2:
      return "ERROR_SXS_INVALID_ACTCTXDATA_FORMAT";  // ERROR_SXS_INVALID_ACTCTXDATA_FORMAT
    case 0x36b3:
switchD_140004457_caseD_800736b3:
      return "ERROR_SXS_ASSEMBLY_NOT_FOUND";  // ERROR_SXS_ASSEMBLY_NOT_FOUND
    case 0x36b4:
switchD_140004457_caseD_800736b4:
      return "ERROR_SXS_MANIFEST_FORMAT_ERROR";  // ERROR_SXS_MANIFEST_FORMAT_ERROR
    case 0x36b5:
switchD_140004457_caseD_800736b5:
      return "ERROR_SXS_MANIFEST_PARSE_ERROR";  // ERROR_SXS_MANIFEST_PARSE_ERROR
    case 0x36b6:
switchD_140004457_caseD_800736b6:
      return "ERROR_SXS_ACTIVATION_CONTEXT_DISABLED";  // ERROR_SXS_ACTIVATION_CONTEXT_DISABLED
    case 0x36b7:
switchD_140004457_caseD_800736b7:
      return "ERROR_SXS_KEY_NOT_FOUND";  // ERROR_SXS_KEY_NOT_FOUND
    case 0x36b8:
switchD_140004457_caseD_800736b8:
      return "ERROR_SXS_VERSION_CONFLICT";  // ERROR_SXS_VERSION_CONFLICT
    case 0x36b9:
switchD_140004457_caseD_800736b9:
      return "ERROR_SXS_WRONG_SECTION_TYPE";  // ERROR_SXS_WRONG_SECTION_TYPE
    case 0x36ba:
switchD_140004457_caseD_800736ba:
      return "ERROR_SXS_THREAD_QUERIES_DISABLED";  // ERROR_SXS_THREAD_QUERIES_DISABLED
    case 0x36bb:
switchD_140004457_caseD_800736bb:
      return "ERROR_SXS_PROCESS_DEFAULT_ALREADY_SET";  // ERROR_SXS_PROCESS_DEFAULT_ALREADY_SET
    case 0x36bc:
switchD_140004457_caseD_800736bc:
      return "ERROR_SXS_UNKNOWN_ENCODING_GROUP";  // ERROR_SXS_UNKNOWN_ENCODING_GROUP
    case 0x36bd:
switchD_140004457_caseD_800736bd:
      return "ERROR_SXS_UNKNOWN_ENCODING";  // ERROR_SXS_UNKNOWN_ENCODING
    case 0x36be:
switchD_140004457_caseD_800736be:
      return "ERROR_SXS_INVALID_XML_NAMESPACE_URI";  // ERROR_SXS_INVALID_XML_NAMESPACE_URI
    case 0x36bf:
switchD_140004457_caseD_800736bf:
      return "ERROR_SXS_ROOT_MANIFEST_DEPENDENCY_NOT_INSTALLED";  // ERROR_SXS_ROOT_MANIFEST_DEPENDENCY_NOT_INSTALLED
    case 0x36c0:
switchD_140004457_caseD_800736c0:
      return "ERROR_SXS_LEAF_MANIFEST_DEPENDENCY_NOT_INSTALLED";  // ERROR_SXS_LEAF_MANIFEST_DEPENDENCY_NOT_INSTALLED
    case 0x36c1:
      goto switchD_14000c813_caseD_36c1;
    case 0x36c2:
      goto switchD_140004487_caseD_800736c2;
    case 0x36c3:
      goto switchD_140004487_caseD_800736c3;
    case 0x36c4:
      goto switchD_140004487_caseD_800736c4;
    case 0x36c5:
      goto switchD_140004487_caseD_800736c5;
    case 0x36c6:
      goto switchD_140004487_caseD_800736c6;
    case 0x36c7:
      goto switchD_140004487_caseD_800736c7;
    case 0x36c8:
      goto switchD_140004487_caseD_800736c8;
    case 0x36c9:
      goto switchD_140004487_caseD_800736c9;
    case 0x36ca:
      goto switchD_140004487_caseD_800736ca;
    case 0x36cb:
      goto switchD_140004487_caseD_800736cb;
    case 0x36cc:
      goto switchD_140004487_caseD_800736cc;
    case 0x36cd:
      goto switchD_140004487_caseD_800736cd;
    case 0x36ce:
      goto switchD_140004487_caseD_800736ce;
    case 0x36cf:
      goto switchD_140004487_caseD_800736cf;
    case 0x36d0:
      goto switchD_140004487_caseD_800736d0;
    case 0x36d1:
      goto switchD_140004487_caseD_800736d1;
    case 0x36d2:
      goto switchD_140004487_caseD_800736d2;
    case 0x36d3:
      goto switchD_140004487_caseD_800736d3;
    case 0x36d4:
      goto switchD_140004487_caseD_800736d4;
    case 0x36d5:
      goto switchD_140004487_caseD_800736d5;
    case 0x36d6:
      goto switchD_140004487_caseD_800736d6;
    case 0x36d7:
      goto switchD_140004487_caseD_800736d7;
    case 0x36d8:
      goto switchD_140004487_caseD_800736d8;
    case 0x36d9:
      goto switchD_140004487_caseD_800736d9;
    case 0x36da:
      goto switchD_140004487_caseD_800736da;
    case 0x36db:
      goto switchD_140004487_caseD_800736db;
    case 0x36dc:
      goto switchD_140004487_caseD_800736dc;
    case 0x36dd:
      goto switchD_140004487_caseD_800736dd;
    case 0x36de:
      goto switchD_140004487_caseD_800736de;
    case 0x36df:
      goto switchD_140004487_caseD_800736df;
    case 0x36e0:
      goto switchD_140004487_caseD_800736e0;
    case 0x36e1:
      goto switchD_140004487_caseD_800736e1;
    case 0x36e2:
      goto switchD_140004487_caseD_800736e2;
    case 0x36e3:
      goto switchD_140004487_caseD_800736e3;
    case 0x36e4:
      goto switchD_140004487_caseD_800736e4;
    case 0x36e5:
      goto switchD_140004487_caseD_800736e5;
    case 0x36e6:
      goto switchD_140004487_caseD_800736e6;
    case 0x36e7:
      goto switchD_140004487_caseD_800736e7;
    case 0x36e8:
      goto switchD_140004487_caseD_800736e8;
    case 0x36e9:
      goto switchD_140004487_caseD_800736e9;
    case 0x36ea:
      goto switchD_140004487_caseD_800736ea;
    case 0x36eb:
      goto switchD_140004487_caseD_800736eb;
    case 0x36ec:
      goto switchD_140004487_caseD_800736ec;
    case 0x36ed:
      goto switchD_140004487_caseD_800736ed;
    case 0x36ee:
      goto switchD_140004487_caseD_800736ee;
    case 0x36ef:
      goto switchD_140004487_caseD_800736ef;
    case 0x36f0:
      goto switchD_140004487_caseD_800736f0;
    case 0x36f1:
      goto switchD_140004487_caseD_800736f1;
    case 0x36f2:
      goto switchD_140004487_caseD_800736f2;
    case 0x36f3:
      goto switchD_140004487_caseD_800736f3;
    case 0x36f4:
      goto switchD_140004487_caseD_800736f4;
    case 0x36f5:
      goto switchD_140004487_caseD_800736f5;
    case 0x36f6:
      goto switchD_140004487_caseD_800736f6;
    case 0x36f7:
      goto switchD_140004487_caseD_800736f7;
    case 0x36f8:
      goto switchD_140004487_caseD_800736f8;
    case 0x36f9:
      goto switchD_140004487_caseD_800736f9;
    case 0x36fa:
      goto switchD_140004487_caseD_800736fa;
    case 0x36fb:
      goto switchD_140004487_caseD_800736fb;
    case 0x36fc:
      goto switchD_140004487_caseD_800736fc;
    case 0x36fd:
      goto switchD_140004487_caseD_800736fd;
    case 0x36fe:
      goto switchD_140004487_caseD_800736fe;
    case 0x36ff:
      goto switchD_140004487_caseD_800736ff;
    case 0x3700:
      goto switchD_140004487_caseD_80073700;
    }
  }
  else if (error_code < 0x40251) {
    if (error_code == 0x40250) {
      return "VFW_S_RESOURCE_NOT_NEEDED";  // VFW_S_RESOURCE_NOT_NEEDED
    }
    if (error_code < 0x40151) {
      if (error_code == 0x40150) {
        return "REGDB_S_FIRST";  // REGDB_S_FIRST
      }
      if (error_code < 0x40011) {
        if (error_code == 0x40010) {
          return "WBEM_S_PARTIAL_RESULTS";  // WBEM_S_PARTIAL_RESULTS
        }
        if (error_code < 0x40003) {
          if (error_code == 0x40002) {
            return "OLE_S_MAC_CLIPFORMAT & MS_S_NOUPDATE & WBEM_S_RESET_TO_DEFAULT";  // OLE_S_MAC_CLIPFORMAT & MS_S_NOUPDATE & WBEM_S_RESET_TO_DEFAULT
          }
          if (error_code == 0x30201) {
            return "STG_S_BLOCK";  // STG_S_BLOCK
          }
          if (error_code == 0x30202) {
            return "STG_S_RETRYNOW";  // STG_S_RETRYNOW
          }
          if (error_code == 0x30203) {
            return "STG_S_MONITORING";  // STG_S_MONITORING
          }
          if (error_code == 0x30204) {
            return "STG_S_MULTIPLEOPENS";  // STG_S_MULTIPLEOPENS
          }
          if (error_code == 0x30205) {
            return "STG_S_CONSOLIDATIONFAILED";  // STG_S_CONSOLIDATIONFAILED
          }
          if (error_code == 0x30206) {
            return "STG_S_CANNOTCONSOLIDATE";  // STG_S_CANNOTCONSOLIDATE
          }
          if (error_code == 0x40000) {
            return "OLE_S_FIRST";  // OLE_S_FIRST
          }
          if (error_code == 0x40001) {
            return "OLE_S_STATIC & MS_S_PENDING & WBEM_S_ALREADY_EXISTS";  // OLE_S_STATIC & MS_S_PENDING & WBEM_S_ALREADY_EXISTS
          }
        }
        else {
          if (error_code == 0x40003) {
            return "MS_S_ENDOFSTREAM & WBEM_S_DIFFERENT";  // MS_S_ENDOFSTREAM & WBEM_S_DIFFERENT
          }
          if (error_code == 0x40004) {
            return "WBEM_S_TIMEDOUT";  // WBEM_S_TIMEDOUT
          }
          if (error_code == 0x40005) {
            return "WBEM_S_NO_MORE_DATA";  // WBEM_S_NO_MORE_DATA
          }
          if (error_code == 0x40006) {
            return "WBEM_S_OPERATION_CANCELLED";  // WBEM_S_OPERATION_CANCELLED
          }
          if (error_code == 0x40007) {
            return "WBEM_S_PENDING";  // WBEM_S_PENDING
          }
          if (error_code == 0x40008) {
            return "WBEM_S_DUPLICATE_OBJECTS";  // WBEM_S_DUPLICATE_OBJECTS
          }
          if (error_code == 0x40009) {
            return "WBEM_S_ACCESS_DENIED";  // WBEM_S_ACCESS_DENIED
          }
        }
      }
      else if (error_code < 0x40111) {
        if (error_code == 0x40110) {
          return "CLASSFACTORY_S_FIRST";  // CLASSFACTORY_S_FIRST
        }
        if (error_code == 0x40017) {
          return "WBEM_S_SOURCE_NOT_AVAILABLE";  // WBEM_S_SOURCE_NOT_AVAILABLE
        }
        if (error_code == 0x400ff) {
          return "OLE_S_LAST";  // OLE_S_LAST
        }
        if (error_code == 0x40100) {
          return "DRAGDROP_S_FIRST";  // DRAGDROP_S_FIRST
        }
        if (error_code == 0x40101) {
          return "DRAGDROP_S_CANCEL";  // DRAGDROP_S_CANCEL
        }
        if (error_code == 0x40102) {
          return "DRAGDROP_S_USEDEFAULTCURSORS";  // DRAGDROP_S_USEDEFAULTCURSORS
        }
        if (error_code == 0x40103) {
          return "VFW_S_NO_MORE_ITEMS";  // VFW_S_NO_MORE_ITEMS
        }
        if (error_code == 0x4010f) {
          return "DRAGDROP_S_LAST";  // DRAGDROP_S_LAST
        }
      }
      else {
        if (error_code == 0x4011f) {
          return "CLASSFACTORY_S_LAST";  // CLASSFACTORY_S_LAST
        }
        if (error_code == 0x40120) {
          return "MARSHAL_S_FIRST";  // MARSHAL_S_FIRST
        }
        if (error_code == 0x4012f) {
          return "MARSHAL_S_LAST";  // MARSHAL_S_LAST
        }
        if (error_code == 0x40130) {
          return "DATA_S_FIRST";  // DATA_S_FIRST
        }
        if (error_code == 0x4013f) {
          return "DATA_S_LAST";  // DATA_S_LAST
        }
        if (error_code == 0x40140) {
          return "VIEW_S_FIRST";  // VIEW_S_FIRST
        }
        if (error_code == 0x4014f) {
          return "VIEW_S_LAST";  // VIEW_S_LAST
        }
      }
    }
    else if (error_code < 0x401d0) {
      if (error_code == 0x401cf) {
        return "CONVERT10_S_LAST";  // CONVERT10_S_LAST
      }
      if (error_code < 0x40190) {
        if (error_code == 0x4018f) {
          return "OLEOBJ_S_LAST";  // OLEOBJ_S_LAST
        }
        if (error_code == 0x4015f) {
          return "REGDB_S_LAST";  // REGDB_S_LAST
        }
        if (error_code == 0x40170) {
          return "CACHE_S_FIRST";  // CACHE_S_FIRST
        }
        if (error_code == 0x40171) {
          return "CACHE_S_SAMECACHE";  // CACHE_S_SAMECACHE
        }
        if (error_code == 0x40172) {
          return "CACHE_S_SOMECACHES_NOTUPDATED";  // CACHE_S_SOMECACHES_NOTUPDATED
        }
        if (error_code == 0x4017f) {
          return "CACHE_S_LAST";  // CACHE_S_LAST
        }
        if (error_code == 0x40180) {
          return "OLEOBJ_S_FIRST";  // OLEOBJ_S_FIRST
        }
        if (error_code == 0x40181) {
          return "OLEOBJ_S_CANNOT_DOVERB_NOW";  // OLEOBJ_S_CANNOT_DOVERB_NOW
        }
        if (error_code == 0x40182) {
          return "OLEOBJ_S_INVALIDHWND";  // OLEOBJ_S_INVALIDHWND
        }
      }
      else {
        if (error_code == 0x40190) {
          return "CLIENTSITE_S_FIRST";  // CLIENTSITE_S_FIRST
        }
        if (error_code == 0x4019f) {
          return "CLIENTSITE_S_LAST";  // CLIENTSITE_S_LAST
        }
        if (error_code == 0x401a0) {
          return "INPLACE_S_FIRST";  // INPLACE_S_FIRST
        }
        if (error_code == 0x401af) {
          return "INPLACE_S_LAST";  // INPLACE_S_LAST
        }
        if (error_code == 0x401b0) {
          return "ENUM_S_FIRST";  // ENUM_S_FIRST
        }
        if (error_code == 0x401bf) {
          return "ENUM_S_LAST";  // ENUM_S_LAST
        }
        if (error_code == 0x401c0) {
          return "CONVERT10_S_FIRST";  // CONVERT10_S_FIRST
        }
      }
    }
    else if (error_code < 0x401e8) {
      if (error_code == 0x401e7) {
        return "MK_S_MONIKERALREADYREGISTERED";  // MK_S_MONIKERALREADYREGISTERED
      }
      if (error_code == 0x401d0) {
        return "CLIPBRD_S_FIRST";  // CLIPBRD_S_FIRST
      }
      if (error_code == 0x401df) {
        return "CLIPBRD_S_LAST";  // CLIPBRD_S_LAST
      }
      if (error_code == 0x401e0) {
        return "MK_S_FIRST";  // MK_S_FIRST
      }
      if (error_code == 0x401e2) {
        return "MK_S_REDUCED_TO_SELF";  // MK_S_REDUCED_TO_SELF
      }
      if (error_code == 0x401e4) {
        return "MK_S_ME";  // MK_S_ME
      }
      if (error_code == 0x401e5) {
        return "MK_S_HIM";  // MK_S_HIM
      }
      if (error_code == 0x401e6) {
        return "MK_S_US";  // MK_S_US
      }
    }
    else {
      if (error_code == 0x401ef) {
        return "MK_S_LAST";  // MK_S_LAST
      }
      if (error_code == 0x40202) {
        return "EVENT_S_NOSUBSCRIBERS";  // EVENT_S_NOSUBSCRIBERS
      }
      if (error_code == 0x4022d) {
        return "VFW_S_DUPLICATE_NAME";  // VFW_S_DUPLICATE_NAME
      }
      if (error_code == 0x40237) {
        return "VFW_S_STATE_INTERMEDIATE";  // VFW_S_STATE_INTERMEDIATE
      }
      if (error_code == 0x40242) {
        return "VFW_S_PARTIAL_RENDER";  // VFW_S_PARTIAL_RENDER
      }
      if (error_code == 0x40245) {
        return "VFW_S_SOME_DATA_IGNORED";  // VFW_S_SOME_DATA_IGNORED
      }
      if (error_code == 0x40246) {
        return "VFW_S_CONNECTIONS_DEFERRED";  // VFW_S_CONNECTIONS_DEFERRED
      }
    }
  }
  else if (error_code < 0x4d00b) {
    if (error_code == 0x4d00a) {
      return "XACT_S_LOCALLY_OK";  // XACT_S_LOCALLY_OK
    }
    if (error_code < 0x41304) {
      if (error_code == 0x41303) {
        return "SCHED_S_TASK_HAS_NOT_RUN";  // SCHED_S_TASK_HAS_NOT_RUN
      }
      if (error_code < 0x40271) {
        if (error_code == 0x40270) {
          return "VFW_S_NO_STOP_TIME";  // VFW_S_NO_STOP_TIME
        }
        if (error_code == 0x40254) {
          return "VFW_S_MEDIA_TYPE_IGNORED";  // VFW_S_MEDIA_TYPE_IGNORED
        }
        if (error_code == 0x40257) {
          return "VFW_S_VIDEO_NOT_RENDERED";  // VFW_S_VIDEO_NOT_RENDERED
        }
        if (error_code == 0x40258) {
          return "VFW_S_AUDIO_NOT_RENDERED";  // VFW_S_AUDIO_NOT_RENDERED
        }
        if (error_code == 0x4025a) {
          return "VFW_S_RPZA";  // VFW_S_RPZA
        }
        if (error_code == 0x40260) {
          return "VFW_S_ESTIMATED";  // VFW_S_ESTIMATED
        }
        if (error_code == 0x40263) {
          return "VFW_S_RESERVED";  // VFW_S_RESERVED
        }
        if (error_code == 0x40267) {
          return "VFW_S_STREAM_OFF";  // VFW_S_STREAM_OFF
        }
        if (error_code == 0x40268) {
          return "VFW_S_CANT_CUE";  // VFW_S_CANT_CUE
        }
      }
      else {
        if (error_code == 0x4027e) {
          return "VFW_S_NOPREVIEWPIN";  // VFW_S_NOPREVIEWPIN
        }
        if (error_code == 0x40280) {
          return "VFW_S_DVD_NON_ONE_SEQUENTIAL";  // VFW_S_DVD_NON_ONE_SEQUENTIAL
        }
        if (error_code == 0x4028c) {
          return "VFW_S_DVD_CHANNEL_CONTENTS_NOT_AVAILABLE";  // VFW_S_DVD_CHANNEL_CONTENTS_NOT_AVAILABLE
        }
        if (error_code == 0x4028d) {
          return "VFW_S_DVD_NOT_ACCURATE";  // VFW_S_DVD_NOT_ACCURATE
        }
        if (error_code == 0x41300) {
          return "SCHED_S_TASK_READY";  // SCHED_S_TASK_READY
        }
        if (error_code == 0x41301) {
          return "SCHED_S_TASK_RUNNING";  // SCHED_S_TASK_RUNNING
        }
        if (error_code == 0x41302) {
          return "SCHED_S_TASK_DISABLED";  // SCHED_S_TASK_DISABLED
        }
      }
    }
    else if (error_code < 0x4d003) {
      if (error_code == 0x4d002) {
        return "XACT_S_READONLY";  // XACT_S_READONLY
      }
      if (error_code == 0x41304) {
        return "SCHED_S_TASK_NO_MORE_RUNS";  // SCHED_S_TASK_NO_MORE_RUNS
      }
      if (error_code == 0x41305) {
        return "SCHED_S_TASK_NOT_SCHEDULED";  // SCHED_S_TASK_NOT_SCHEDULED
      }
      if (error_code == 0x41306) {
        return "SCHED_S_TASK_TERMINATED";  // SCHED_S_TASK_TERMINATED
      }
      if (error_code == 0x41307) {
        return "SCHED_S_TASK_NO_VALID_TRIGGERS";  // SCHED_S_TASK_NO_VALID_TRIGGERS
      }
      if (error_code == 0x41308) {
        return "SCHED_S_EVENT_TRIGGER";  // SCHED_S_EVENT_TRIGGER
      }
      if (error_code == 0x4d000) {
        return "XACT_S_FIRST";  // XACT_S_FIRST
      }
      if (error_code == 0x4d001) {
        return "XACT_S_DEFECT";  // XACT_S_DEFECT
      }
    }
    else {
      if (error_code == 0x4d003) {
        return "XACT_S_SOMENORETAIN";  // XACT_S_SOMENORETAIN
      }
      if (error_code == 0x4d004) {
        return "XACT_S_OKINFORM";  // XACT_S_OKINFORM
      }
      if (error_code == 0x4d005) {
        return "XACT_S_MADECHANGESCONTENT";  // XACT_S_MADECHANGESCONTENT
      }
      if (error_code == 0x4d006) {
        return "XACT_S_MADECHANGESINFORM";  // XACT_S_MADECHANGESINFORM
      }
      if (error_code == 0x4d007) {
        return "XACT_S_ALLNORETAIN";  // XACT_S_ALLNORETAIN
      }
      if (error_code == 0x4d008) {
        return "XACT_S_ABORTING";  // XACT_S_ABORTING
      }
      if (error_code == 0x4d009) {
        return "XACT_S_SINGLEPHASE";  // XACT_S_SINGLEPHASE
      }
    }
  }
  else if (error_code < 0x15000b) {
    if (error_code == 0x15000a) {
      return "DV_HALFDUPLEX";  // DV_HALFDUPLEX
    }
    if (error_code < 0x90315) {
      if (error_code == 0x90314) {
        return "SEC_I_COMPLETE_AND_CONTINUE";  // SEC_I_COMPLETE_AND_CONTINUE
      }
      if (error_code == 0x4d010) {
        return "XACT_S_LAST";  // XACT_S_LAST
      }
      if (error_code == 0x4e000) {
        return "CONTEXT_S_FIRST";  // CONTEXT_S_FIRST
      }
      if (error_code == 0x4e02f) {
        return "CONTEXT_S_LAST";  // CONTEXT_S_LAST
      }
      if (error_code == 0x80012) {
        return "CO_S_NOTALLINTERFACES";  // CO_S_NOTALLINTERFACES
      }
      if (error_code == 0x80013) {
        return "CO_S_MACHINENAMENOTFOUND";  // CO_S_MACHINENAMENOTFOUND
      }
      if (error_code == 0x90312) {
        return "SEC_I_CONTINUE_NEEDED";  // SEC_I_CONTINUE_NEEDED
      }
      if (error_code == 0x90313) {
        return "SEC_I_COMPLETE_NEEDED";  // SEC_I_COMPLETE_NEEDED
      }
    }
    else {
      if (error_code == 0x90315) {
        return "SEC_I_LOCAL_LOGON";  // SEC_I_LOCAL_LOGON
      }
      if (error_code == 0x90317) {
        return "SEC_I_CONTEXT_EXPIRED";  // SEC_I_CONTEXT_EXPIRED
      }
      if (error_code == 0x90320) {
        return "SEC_I_INCOMPLETE_CREDENTIALS";  // SEC_I_INCOMPLETE_CREDENTIALS
      }
      if (error_code == 0x90321) {
        return "SEC_I_RENEGOTIATE";  // SEC_I_RENEGOTIATE
      }
      if (error_code == 0x90323) {
        return "SEC_I_NO_LSA_CONTEXT";  // SEC_I_NO_LSA_CONTEXT
      }
      if (error_code == 0x91012) {
        return "CRYPT_I_NEW_PROTECTION_REQUIRED";  // CRYPT_I_NEW_PROTECTION_REQUIRED
      }
      if (error_code == 0x150005) {
        return "DV_FULLDUPLEX";  // DV_FULLDUPLEX
      }
    }
  }
  else if (error_code < 0x8781203) {
    if (error_code == 0x8781202) {
      return "DMUS_S_END";  // DMUS_S_END
    }
    if (error_code == 0x150010) {
      return "DV_PENDING";  // DV_PENDING
    }
    if (error_code == 0x876086f) {
      return "D3DOK_NOAUTOGEN";  // D3DOK_NOAUTOGEN
    }
    if (error_code == 0x878000a) {
      return "DS_NO_VIRTUALIZATION";  // DS_NO_VIRTUALIZATION
    }
    if (error_code == 0x8781091) {
      return "DMUS_S_PARTIALLOAD";  // DMUS_S_PARTIALLOAD
    }
    if (error_code == 0x8781092) {
      return "DMUS_S_PARTIALDOWNLOAD";  // DMUS_S_PARTIALDOWNLOAD
    }
    if (error_code == 0x8781200) {
      return "DMUS_S_REQUEUE";  // DMUS_S_REQUEUE
    }
    if (error_code == 0x8781201) {
      return "DMUS_S_FREE";  // DMUS_S_FREE
    }
  }
  else {
    if (error_code == 0x8781210) {
      return "DMUS_S_STRING_TRUNCATED";  // DMUS_S_STRING_TRUNCATED
    }
    if (error_code == 0x8781211) {
      return "DMUS_S_LAST_TOOL";  // DMUS_S_LAST_TOOL
    }
    if (error_code == 0x8781212) {
      return "DMUS_S_OVER_CHORD";  // DMUS_S_OVER_CHORD
    }
    if (error_code == 0x8781213) {
      return "DMUS_S_UP_OCTAVE";  // DMUS_S_UP_OCTAVE
    }
    if (error_code == 0x8781214) {
      return "DMUS_S_DOWN_OCTAVE";  // DMUS_S_DOWN_OCTAVE
    }
    if (error_code == 0x8781215) {
      return "DMUS_S_NOBUFFERCONTROL";  // DMUS_S_NOBUFFERCONTROL
    }
    if (error_code == 0x8781216) {
      return "DMUS_S_GARBAGE_COLLECTED";  // DMUS_S_GARBAGE_COLLECTED
    }
  }
  return "Unknown";  // Unknown
}
REIMPL_REPLACE(0x140001000,engine::graphics::Diagnostic_Name);
}
