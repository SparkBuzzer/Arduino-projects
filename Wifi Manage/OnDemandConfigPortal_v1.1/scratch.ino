
//https://randomnerdtutorials.com/esp8266-web-server/
//https://tttapa.github.io/ESP8266/Chap09%20-%20Web%20Server.html

//https://gist.github.com/felixebert/55f3f191aeee188f5299fd674fdd2bfc
////        digitalWrite(buzzer,HIGH);
////        delay(250);
////        digitalWrite(buzzer,LOW);
////        delay(250);
////
////          client.println("HTTP/1.1 200 OK");
////  client.println("Content-Type: text/html");
////  client.println(""); //  do not forget this one
////  client.println("<!DOCTYPE HTML>");
////  client.println("<html>");
////
////  client.print("<h1><div style='text-align:center'><span style='font-family:Helvetica;text-color:red;float:top'>Door Will Be Open For 5sec</span></div></h1>");
//// 
////
////  client.println("<br><br>");
////  client.println("<a href=\"/open\"\"><button style='width:40%;height:150px;margin:auto;display:block;'><h1>Door Open</h1> </button></a><br />");
//////  /client.println("<a href=\"/close\"\"><button style='width:45%;height:400px;align:center'>Door Close </button></a><br />");  
////  client.println("</html>");
//
//
//  server.on("/", []() {
//  
//    server.on("/open", handleRoot);
//server.on("/close", handleRoot0);
//     String content = "<html><body><H2>hello, you successfully connected to esp8266!</H2><br>";
//
//
//      content += "<h1><div style='text-align:center'><span style='font-family:Helvetica;text-color:red;float:top'>Door Will Be Open For 5sec</span></div></h1>";
// 
//
//  content += "<br><br>";
//  content += "<a href=\"/open\"\"><button style='width:40%;height:150px;margin:auto;display:block;'><h1>Door Open</h1> </button></a><br />";
//content += "<a href=\"/close\"\"><button style='width:45%;height:400px;align:center'>Door Close </button></a><br />";  
//
//
// 
//     content += "You can access this page until you <a href=\"/login?DISCONNECT=YES\">disconnect</a></body></html>";
//    server.send(200, "text/html", content);
//  });
//  server.begin();
//
//  Serial.print("Open http://");
//  Serial.print(WiFi.localIP());
//  Serial.println("/ in your browser to see it working");





// server.on("/", HTTP_GET, handleRoot);        // Call the 'handleRoot' function when a client requests URI "/"
//  server.on("/login", HTTP_POST, handleLogin); // Call the 'handleLogin' function when a POST request is made to URI "/login"


  
