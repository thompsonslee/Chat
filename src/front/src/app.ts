console.log("hello!!");



const link = "http://localhost:8080"


//need to check cookies. if no cookie, go login screen
const body = document.body;




interface html{
    login: string,
}

async function main(){
    const login: string = await getHTML("/login.html")

    document.body.innerHTML = login;
}


async function getHTML(name:string):Promise<string> {

    const http = {
        method: "GET", 
        Headers: {
            "Content-Type ": "application/json"
        }
    }

    const res:Response = await fetch(link + name, http);

    return res.text();
}
main();
//if no cookie, fetch login screen html
