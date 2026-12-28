#ifndef v20cmp_HttpH
#define v20cmp_HttpH
#include <vcl.h>
class PACKAGE TNetHTTPClient : public TComponent
{
public:
    __fastcall virtual TNetHTTPClient(TComponent *Owner) : TComponent(Owner) {}
};
class PACKAGE TNetHTTPRequest : public TNetHTTPClient
{
public:
    __fastcall virtual TNetHTTPRequest(TComponent *Owner) : TNetHTTPClient(Owner) {}
};
enum TAuthTargetType { attProxy, attServer };
enum TAuthPersistenceType { aptRequest, aptClient };
enum TMouseActivate { maDefault, maActivate, maActivateAndEat, maNoActivate, maNoActivateAndEat };
class IHTTPResponse;
class TURLRequest;
class TCertificateList;
struct TCertificate;
#endif
