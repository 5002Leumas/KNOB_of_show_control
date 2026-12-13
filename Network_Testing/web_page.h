

#ifndef _WEB_PAGE_H_
#define _WEB_PAGE_H_

#define index_page "<!DOCTYPE html>"                                            \
                   "<html lang=\"en\">"                                         \
                   "<head>"                                                     \
                   "<meta charset=\"UTF-8\">"                                   \
                   "<title>HTTP Server Example</title>"                         \
                   "</head>"                                                    \
                   "<body>"                                                     \
                   "<h1>This will eventually be a Knob!</h1> "                  \
                   "<p> This is a server at IP 10.101.1.101 <\p>"               \
                   "<p id=\"demo\"></p>"                                        \
                   "<script>"                                                   \
                   "document.getElementById(\"demo\").innerText = \" Hello \";" \
                   "</script>"                                                  \
                   "</body>"                                                    \
                   "</html>"

#endif /* _WEB_PAGE_H_ */
