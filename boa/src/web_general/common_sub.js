// when a html include init.js and common.js at the same time, the function $(function() { }) in init.js 
// will be corvered by function $(a){} in common.js, cause the page not be refreshed correctly. 
// These htmls could add functions in common_sub.js and include it to avoid such conflicks.

function postTableEncrypt(postobj, formobj)
{
	var obj;
	var inputVal = "";
	var csum = 0;
	var i, name, value;
	//1. encodeURIComponent can not encode such characters: !,',(,),*,-,.,_,~
	//   while !,',(,),~ should be encoded to %21, %27, %28, %29, %7E
	//2. encodeURIComponent will encode space key as %20, while it will be posted as +, so we should translate %20 to +
	//var dic = {"!": "%21", "'": "%27", "(": "%28", ")": "%29", "~": "%7E", "%20": "+"};

	if (formobj.elements.length)
	{
		for(i=0; i<formobj.elements.length; i++)
		{
			obj=formobj[i];

			if (obj.name==undefined || obj.name=="" || obj.name=="postSecurityFlag" || obj.name=="csrftoken")
				continue;
			
			if (obj.disabled == true)
				continue;

			if ((obj.type != 'submit') && (obj.type != 'reset') && (obj.type != 'button'))
			{
				if (obj.type == 'radio' || obj.type == 'checkbox')
				{
					if (obj.checked)
					{
						name = obj.name;
						name = name.replace(/\[/gm, "%5B");
						name = name.replace(/\]/gm, "%5D");
						value = encodeURIComponent(obj.value);
						value = value.replace(/!/gm, "%21");
						value = value.replace(/\'/gm, "%27");
						value = value.replace(/\(/gm, "%28");
						value = value.replace(/\)/gm, "%29");
						value = value.replace(/~/gm, "%7E");
						value = value.replace(/%20/gm, "+");
						inputVal += name + "=" + value + "&";
					}
				}
				else if (obj.type == 'select-one' || obj.type == 'select-multiple')
				{
					if (obj.value != "")
					{
						name = obj.name;
						name = name.replace(/\[/gm, "%5B");
						name = name.replace(/\]/gm, "%5D");
						value = encodeURIComponent(obj.value);
						value = value.replace(/!/gm, "%21");
						value = value.replace(/\'/gm, "%27");
						value = value.replace(/\(/gm, "%28");
						value = value.replace(/\)/gm, "%29");
						value = value.replace(/~/gm, "%7E");
						value = value.replace(/%20/gm, "+");
						inputVal += name + "=" + value + "&";
					}
					else if((obj.selectedIndex>=0) && (obj.options[obj.selectedIndex].text != ""))//for ie8
					{
						name = obj.name;
						name = name.replace(/\[/gm, "%5B");
						name = name.replace(/\]/gm, "%5D");
						value = encodeURIComponent(obj.options[obj.selectedIndex].text);
						value = value.replace(/\[/gm, "%5B");
						value = value.replace(/\]/gm, "%5D");
						value = value.replace(/!/gm, "%21");
						value = value.replace(/\'/gm, "%27");
						value = value.replace(/\(/gm, "%28");
						value = value.replace(/\)/gm, "%29");
						value = value.replace(/~/gm, "%7E");
						value = value.replace(/%20/gm, "+");
						inputVal += name + "=" + value + "&";
					}
				}
				else
				{
					name = obj.name;
					name = name.replace(/\[/gm, "%5B");
					name = name.replace(/\]/gm, "%5D");
					value = encodeURIComponent(obj.value);
					value = value.replace(/!/gm, "%21");
					value = value.replace(/\'/gm, "%27");
					value = value.replace(/\(/gm, "%28");
					value = value.replace(/\)/gm, "%29");
					value = value.replace(/~/gm, "%7E");
					value = value.replace(/%20/gm, "+");
					inputVal += name + "=" + value + "&";
				}
			}
			else
			{
				if (obj.isclick == 1)
				{
					obj.isclick = 0;
					name = obj.name;
					name = name.replace(/\[/gm, "%5B");
					name = name.replace(/\]/gm, "%5D");
					value = encodeURIComponent(obj.value);
					value = value.replace(/!/gm, "%21");
					value = value.replace(/\'/gm, "%27");
					value = value.replace(/\(/gm, "%28");
					value = value.replace(/\)/gm, "%29");
					value = value.replace(/~/gm, "%7E");
					value = value.replace(/%20/gm, "+");
					inputVal += name + "=" + value + "&";
				}
			}
		}
	}
	
	//alert("post: " + inputVal + " length: " + inputVal.length);

	i = 0;
	while (i<inputVal.length)
	{
		if ((i+4) > inputVal.length)
		{
			if (i < inputVal.length)
				csum += (inputVal.charCodeAt(i)<<24);
			if ((i+1) < inputVal.length)
				csum += (inputVal.charCodeAt(i+1)<<16);
			if ((i+2) < inputVal.length)
				csum += (inputVal.charCodeAt(i+2)<<8);
			
			break;
		}
		else
		{
			csum += (inputVal.charCodeAt(i)<<24) + (inputVal.charCodeAt(i+1)<<16) + (inputVal.charCodeAt(i+2)<<8) + inputVal.charCodeAt(i+3);
			i += 4;
		}
	}
	csum = (csum & 0xffff) + (csum >> 16);
	csum = csum&0xffff;
	csum = (~csum)&0xffff;
	
	//doc.getElementsByName("postSecurityFlag")[0].value = csum;
	postobj.value = csum;
}
