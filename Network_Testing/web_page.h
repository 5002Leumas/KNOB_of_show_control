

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
                   "<div class='card'>"                                         \
                   "<h3>Current Encoder</h3>"                                   \
                   "<span id='enc'>0</span>"                                    \
                   "</div>"                                                     \
                   "</body>"                                                    \
                   "</html>"                                                    \
                   "<script>"                                                   \
                   "function updateEnc(){"                                      \
                   " fetch('encoder.cgi')"                                      \
                   " .then(r=>r.json())"                                        \
                   " .then(data=>{"                                             \
                   " document.getElementById('enc').innerHTML = data.enc;"      \
                   " });"                                                       \
                   "}"                                                          \
                   "setInterval(updateEnc, 1000);"                              \
                   "updateEnc();"                                               \
                   "</script>"

#endif /* _WEB_PAGE_H_ */
