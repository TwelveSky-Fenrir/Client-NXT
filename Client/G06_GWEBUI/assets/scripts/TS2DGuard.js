var ts2dguard = {
    id: "DGuardText",
    html: {},
    http: {
        res: "",
        headers: "",
        body: "",
    },
    changeLoginMode: false,
};

ts2dguard.html = document.getElementById( ts2dguard.id );
ts2dguard.html.innerHTML = "Searching for your IP address...";

ts2dguard.reset = function() {
    this.http.body = "";
    this.http.headers = "";
}

/**
 * 
 * @param {string} data 
 * @returns 
 */
ts2dguard.parse = function(data) {
    if(!data || !data.length) return;
    
    this.reset();
    this.http.body = "SUCCEED";
    //if(data.indexOf("HTTP/1.1") !== -1)
    //    this.http.body = "SUCCEED";
    //else
    //    this.http.headers = data;
}

ts2dguard.onInit = function() {
    
    myip(function(response){
        try {
            console.log("myip");
            console.log(response);
            var json= {};
            if( response.indexOf("}") !== -1 )
                json = JSON.parse(response);
            else
                json.ipaddress = response;
            ts2dguard.html.innerHTML = "Your IP Address: " + json.ipaddress + "<br><br>" + "Connecting to TS2DGuard...";
            setTimeout( function() {
                ts2dguard.parse( cpp.http_get( "?myip="+json.ipaddress ) );
                ts2dguard.onConnect();
            }, 10 );
        } catch (error) {
            console.log("parse error");
        }
    });
}
ts2dguard.onInit2 = function() {
    this.parse( cpp.http_get( "0.0.0.0" ) );
    this.onConnect();
}

ts2dguard.onConnect = function() {
    if( this.http.body === "SUCCEED" ) {
        this.setText( this.http.body );
        this.changeLoginMode = true;
    } else if ( this.http.headers.length > 0 ){
        this.setText( this.http.headers );
    } else {
        this.setText( this.http.body );
    }
}

ts2dguard.setText = function(text) {
    this.html.innerHTML = text;
    console.log(text);
}

ts2dguard.off = function() {
    this.html.style.display = "none";
    document.getElementById("DGuardArea").style.display = "none";
}

ts2dguard.changeToLoginMode = function() {
    if(this.changeLoginMode)
    {
        this.changeLoginMode = false;
        return true;
    }
    return false;
}
