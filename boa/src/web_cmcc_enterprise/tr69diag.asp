<!DOCTYPE html PUBLIC "-//W3C//Dtd XHTML 1.0 Transitional//EN" "http://www.w3.org/tr/xhtml1/Dtd/xhtml1-Transitional.dtd">
<html>
<head>
<script>
function update_status()
{
	if(document.getElementById("result").innerHTML == '<B><font color="#FF0000" size="-1"><% multilang(LANG_INFORM_MANUAL_PLEASE_WAIT); %>...</font></B>')
		setTimeout('window.location.reload(true);', 3000);
	else if (document.getElementById("result").innerHTML == "<% multilang(LANG_INFORM_RESULT); %>:<% multilang(LANG_UNINFORM); %>（<% multilang(LANG_ONU_BOOTUP); %>）")
		setTimeout('window.location.reload(true);', 15000);
	else
		setTimeout('window.location.reload(true);', 8000);
}

</script>
</head>
<body id="x_root_body" onload="update_status()">
				<tr>
					<div id="result"><% getInfo("tr069Inform"); %></div>
				</tr>
		
</body>
</html>
