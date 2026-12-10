curl -i -X PATCH "http://10.56.2.38:8090/api/collections/Tachos_ETEC/records/hye02kishd90wzc" \
  -H "Content-Type: application/json" \
  -d '{"Codigo":"P1-01","select":"Peine 1","Llenado":35,"Lleno":false}'

curl -i -X PATCH "http://10.56.2.38:8090/api/collections/Tachos_ETEC/records/hye02kishd90wzc" \
  -H "Content-Type: application/json" \
  -d '{"Codigo":"P1-01","select":"Peine 1","Llenado":90,"Lleno":true}'
