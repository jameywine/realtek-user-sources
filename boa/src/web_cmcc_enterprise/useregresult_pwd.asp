<!DOCTYPE HTML>
<meta http-equiv="X-UA-Compatible" content="IE=EmulateIE7" />
<html>
<head>
<title><% multilang(LANG_CMCC_INTEGRATED_ENTERPRISE_GATEWAY); %></title>
<meta http-equiv=pragma content=no-cache>
<meta http-equiv=cache-control content="no-cache, must-revalidate">
<meta http-equiv=content-type content="text/html; charset=utf-8">
<meta http-equiv=content-script-type content=text/javascript>
<link rel="stylesheet" type="text/css" href="/style/useregresult_pwd.css">
 
<script type='text/javascript'> 
	/* please define the parameters as you need*/
	 var init = 0;
	 var cellwidth= 4;
	 var cellheight= 10; 
	 var progresscolor = '#2bbdd4';  
	 
	 
	 var totalcell=100;
	 var tablewidth=totalcell*cellwidth;	 
	 
   function createTable() {
       var t = document.createElement('table');
	   t.setAttribute('border', '0');
	   t.setAttribute('bordercolor', progresscolor);
	   t.setAttribute('id', 'tbl');
	   t.setAttribute('cellspacing', '0');
	   t.setAttribute('cellpadding', '0');
	   t.style.height = cellheight+"px";
	   t.style.width = tablewidth+"px";
	   
	   
       for (var i = 0; i < 1; i++) {
        var r = t.insertRow(0);

        for (var j = 0; j < totalcell; j++) {
			var c = r.insertCell(0);
			c.style.height = cellheight+"px";
			c.style.width = cellwidth+"px";
        }
       }
      
       var divtable =  document.getElementById('table1');
	   divtable.appendChild(t);
	   divtable.style.height = cellheight+"px";
	   divtable.style.width = tablewidth+"px";
	   document.form1.style.width=tablewidth+"px";
   }
   var bar = 0;
	function count(){
	bar= bar+1
	var table=document.getElementById("tbl");	
	for(i=0; i< bar; i++){
	  var c = table.rows[0].cells[i];
	  c.style.backgroundColor = progresscolor;
	}
	document.form1.percent.value=bar+"%";
	if (bar<totalcell)
	{setTimeout("count()",200);}
	else
	{window.location = "#";}
}

function setProgressVal(val){
	
	pecent_val = val;
	var table=document.getElementById("tbl");	
	for(i=0; i< pecent_val; i++){
	  var c = table.rows[0].cells[i];
	  c.style.backgroundColor = progresscolor;
	}
	document.form1.percent.value=pecent_val+"%";
}

function setProgressDone(){
	setProgressVal(0);
	document.getElementById('progress_id').style.display = 'none';
}

function hideProgress(){
	document.getElementById('progress_id').style.display = 'none';
}

function on_init()
{
	var ok = document.getElementById("ok");

	if (ok) {
		if (window.top != window.self) {
			// in a frame
			ok.style.display = "none";
		} else {
			// the topmost frame
			ok.style.display = "";
		}
	}

	var id_return = document.getElementById("return");
	if(!id_return && !ok)
		setTimeout(function(){
		   window.location.reload(true);
		}, 5000);
}

</script>
</head>

<!--主页代码-->
<body class="body_bg" onload="on_init()">
<div style="height: 10px">
</div>

<div id="reg_bg">

<div id="reg_back">
	<a href="/admin/login.asp"><% multilang(LANG_BACK_TO_LOGIN); %></a>
</div>
<div id="reg_title">
	<p><% multilang(LANG_MENU_QUICK_REGISTER); %></p>
</div>

<table cellspacing="0" width="530" height="300" align="center">
	<tr>
		<td>
			<div id="blank_div" ></div>
			<div class="top_bar">
				<div id="regResult" class=msg>
					<% loginQuickRegisterResult(); %>
				</div>	
			</div>
			
		</td>
	</tr>
</table>
<div id="reg_service" style="display:none">
	<p>中国移动客服热线：</p>
</div>
</div>
<div id="div_login_copyright">
京ICP备05002571号＠中国移动通讯版权所有
</div>
</body>
<%addHttpNoCache();%>
</html>