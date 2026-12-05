using Microsoft.AspNetCore.Mvc;

namespace ServerStudy.Controllers
{
    [ApiController]
    [Route("api/[controller]")]
    public class ValuesController : Controller
    {
        [HttpGet]

        public List<string> Get()
        {
            List<string> msg = new List<string>();
            msg.Add("Test1");
            msg.Add("Test2");
            msg.Add("Test3");

            return msg;
        }

    }
}
