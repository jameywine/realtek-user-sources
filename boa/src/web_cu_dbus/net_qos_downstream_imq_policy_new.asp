<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<html>
<head>
<title>QoS 添加</title>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<style type=text/css>
@import url(/style/default.css);
</style>
<!--系统公共脚本-->
<script language="javascript" src="common.js"></script>
<script language="javascript" type="text/javascript">
var policy = 1;
var rules = new Array();
var queues = new Array();
<% initDownstreamQueuePolicy(); %>

function queue_display() {
	var hrow=lstrc.rows[0];
	var hcell=hrow.cells[1];
	
	if (document.forms[0].queuepolicy[0].checked)
		hcell.innerHTML = "优先级";
	else if(document.forms[0].queuepolicy[1].checked)
		hcell.innerHTML = "权重";
		
	if(lstrc.rows){while(lstrc.rows.length > 1) lstrc.deleteRow(1);}
	for(var i = 0; i < queues.length; i++) {
		var row = lstrc.insertRow(i + 1);
		row.nowrap = true;
		row.vAlign = "center";
		row.align = "center";

		var cell = row.insertCell(0);
		cell.innerHTML = queues[i].qname;
		cell = row.insertCell(1);
		if (document.forms[0].queuepolicy[0].checked)
		{
			cell.innerHTML = queues[i].prio;
			cell = row.insertCell(2);
			if(queues[i].wifiPrior == 0)
				newSel = "<select name=wifiq" + i + " value=0><option value=0 selected=\"selected\">Background<option value=1>Best effort<option value=2>Video<option value=3>Voice</select>";
			else if(queues[i].wifiPrior == 1)
				newSel = "<select name=wifiq" + i + " value=1><option value=0>Background<option value=1 selected=\"selected\">Best effort<option value=2>Video<option value=3>Voice</select>";
			else if(queues[i].wifiPrior == 2)
				newSel = "<select name=wifiq" + i + " value=2><option value=0>Background<option value=1>Best effort<option value=2 selected=\"selected\">Video<option value=3>Voice</select>";
			else if(queues[i].wifiPrior == 3)
				newSel = "<select name=wifiq" + i + " value=3><option value=0>Background<option value=1>Best effort<option value=2>Video<option value=3 selected=\"selected\">Voice</select>";
			cell.innerHTML = newSel;
		}
		else if(document.forms[0].queuepolicy[1].checked)
		{
			cell.innerHTML = "<input type=\"text\" name=w" + i + " value=" + queues[i].weight + " size=3>";
			cell = row.insertCell(2);
			cell.innerHTML = "N/A";
		}
		cell = row.insertCell(3);
		qcheck= queues[i].enable? " checked":"";
		cell.innerHTML = "<input type=\"checkbox\" name=qen" + i + qcheck + ">";
	}
}

function on_init(){
	with(document.forms[0]){
		if(policy != 0 && policy != 1)
			policy = 0;
		queuepolicy[policy].checked = true;
		qosen[qosEnable].checked = true;
		qosPly.style.display = qosEnable==0 ? "none":"block";
		enable_force_weight[totalBandwidthEnable].checked = true;
		enable_dscp_remark[m_dscp_enable].checked = true;
		enable_1p_remark[m_1p_enable].checked = true;
	}
	queue_display();
}

function on_save() {
	with(document.forms[0]) {
		var sbmtstr = "";
		if(queuepolicy[0].checked==true){
			sbmtstr = "policy=0";
		}
		else if(queuepolicy[1].checked==true){ //WRR策略
			sbmtstr = "policy=1";
			var weight=0;
			if(qen0.checked)
				weight+=parseInt(w0.value);
			if(qen1.checked)
				weight+=parseInt(w1.value);
			if(qen2.checked)
				weight+=parseInt(w2.value);				
			if(qen3.checked)
				weight+=parseInt(w3.value);			
			if(qen4.checked)
				weight+=parseInt(w4.value);
			if(qen5.checked)
				weight+=parseInt(w5.value);
			if(qen6.checked)
				weight+=parseInt(w6.value);				
			if(qen7.checked)
				weight+=parseInt(w7.value);
			if(weight!=100){
				alert("WRR策略权重之总合必需为100");
				return false;
			}
		}
		lst.value = sbmtstr;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
			
		submit();
	}	
}

function qosen_click() {
	document.all.qosPly.style.display = document.all.qosen[0].checked ? "none":"block";
}

function qpolicy_click() {
	queue_display();
}

</script>
</head>
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
<blockquote>
	<DIV align="left" style="padding-left:20px; padding-top:5px;">
		<form id="form" action="/boaform/admin/formDownstreamQosPolicy" method="post">
		  <p><strong>QoS配置</strong></p><br>
		  <table>
		  	<tr>
		  		<td>启用QoS:</td>
				<td><input type="radio"  name=qosen value=0 onClick=qosen_click();>禁用</td>	
				<td><input type="radio"  name=qosen value=1 onClick=qosen_click();>启用</td>	
			</tr>
		  </table><br>
		  <div  id="qosPly"  style="display:none">
		  	<tr>
				<td height="27">规则模板:</td>
				<td width="200">
					<% checkWrite("qos_mode"); %>
				</td>
			</tr>
<br>
<br>
  <tr><td width="150px">下行总带宽限制:</td>  
      <td>
   	<input type="radio" name="enable_force_weight" value=0 <% checkWrite("enable_force_weight0"); %>>不启用&nbsp;&nbsp;
   	<input type="radio" name="enable_force_weight" value=1 <% checkWrite("enable_force_weight1"); %>>启用&nbsp;&nbsp;
    </td>
  </tr> 
<br>
<br>
  <tr><td width="150px">DSCP/TC重标记启用开关</td>  
      <td>
   	<input type="radio" name="enable_dscp_remark" value=0 <% checkWrite("enable_dscp_remark0"); %>>不启用&nbsp;&nbsp;
   	<input type="radio" name="enable_dscp_remark" value=1 <% checkWrite("enable_dscp_remark1"); %>>启用&nbsp;&nbsp;
    </td>
  </tr>
<br>
<br>
  <tr><td width="150px">802.1p重标记模式</td>  
      <td>
   	<input type="radio" name="enable_1p_remark" value=0 <% checkWrite("enable_1p_remark0"); %>>不启用&nbsp;&nbsp;
   	<input type="radio" name="enable_1p_remark" value=1 <% checkWrite("enable_1p_remark1"); %>>透传&nbsp;&nbsp;
   	<input type="radio" name="enable_1p_remark" value=2 <% checkWrite("enable_1p_remark2"); %>>改写&nbsp;&nbsp;
    </td>
  </tr>
<br>
<br>
		  <p><strong>下行QoS队列配置</strong></p>
<br>
		  <p>本页面用于配置QoS策略。策略选择项标识当前应用策略。
		  每个网络接口启用QoS后有8个队列，每个队列对应一个优先级，队列数值越小，优先级越高。
		  如果选择的策略为WRR，可以设置8个优先级阵列的权重，权重总和为100，举例为20:20:15:15:10:10:5:5。
		  点击“保存应用”   保存并激活配置。     </p>
<br>
<br>
		  <table>
		  	<tr>
		  		<td>策略选择:</td>
				<td><input type="radio"  name="queuepolicy" value="prio" onClick=qpolicy_click();>绝对优先级策略</td>	
				<td><input type="radio"  name="queuepolicy" value="wrr" onClick=qpolicy_click();>WRR策略</td>	
			</tr>
		  </table>
		  <table class="flat" id="lstrc" border="1" cellpadding="0" cellspacing="1" width="50%">
			<tr class="hdb" align="center" nowrap bgcolor="#3d3d40">
				<td>队列</td>
				<td>优先级</td>
				<td>WLAN优先级</td>
				<td>启用</td>
			</tr>
			<!--
			<tr class="hdb" align="center" nowrap bgcolor="#CCCCCC">
				<td>队列</td>
				<td>权重</td>
				<td>启用</td>
			</tr>
			-->
		  </table>
		  </div>
		  <br><br>
		  <input type="button" class="btnsaveup" value="保存应用" onClick="on_save();">
		  <input type="hidden" id="lst" name="lst" value="">
		  <input type="hidden" name="submit-url" value="/net_qos_downstream_imq_policy_new.asp">
		  <input type="hidden" name="postSecurityFlag" value="">
		</form>
	</DIV>
</blockquote>
</body>
<%addHttpNoCache();%>
</html>