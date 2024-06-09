 #include "HttpDispatcher.hpp"
 
 int HttpDispatcher::run(){
  this->consumeForever();

  // TODO: condiciones de parada

  return 0;
 }

 std::string HttpDispatcher::extractKey(const reqRes_t& data)const{
  std:: string uri = data.httpRequest.getURI();
  // TODO un split de /fact/fact/

  std::string key = uri.substr(1, 5);
  return key;
}