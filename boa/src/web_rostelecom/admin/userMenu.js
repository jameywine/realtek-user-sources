var __GLOBAL__ = {
    pageRoot: ''
};
function generateNav() {
 var navs = {
  active: 0,
  items: [
   {
    name: '<% multilang(LANG_STATUS); %>',
    sub: 0
   },
   {
    name: '<% multilang(LANG_WIZARD); %>',
    sub: 1
   },
   {
    name: '<% multilang(LANG_LAN); %>',
    sub: 2
   },
   {
    name: '<% multilang(LANG_WAN); %>',
    sub: 4
   },
   {
    name: '<% multilang(LANG_SERVICES); %>',
    sub: 5
   },
   {
    name: '<% multilang(LANG_ADVANCE); %>',
    sub: 6
   },
   {
    name: '<% multilang(LANG_DIAGNOSTICS); %>',
    sub: 7
   },
   {
    name: '<% multilang(LANG_ADMIN); %>',
    sub: 8
   }
   ,
   {
    name: '<% multilang(LANG_STATISTICS); %>',
    sub: 9
   }
  ]
 };
 return navs;
}
function renderNav() {
    var nav = generateNav();
    var tpl = $('#nav-tmpl').html();
    var html = juicer(tpl, nav);
    $('#nav').html(html);
 }
function generateSide() {
 var side = [];
 var sub0, sub1, sub2, sub3, sub4, sub5, sub6, sub7, sub8, sub9;
 var pageRoot = __GLOBAL__.pageRoot;
 sub0 = {
  key: 0,
  active: '0-0',
  items: [
            {
                collapsed: false,
                name: '<% multilang(LANG_STATUS); %>',
                items: [
                    {
                        name: '<% multilang(LANG_DEVICE); %>',
                        href: pageRoot + 'admin/status.asp'
                    }
     ,
                    {
                        name: '<% multilang(LANG_IPV6); %>',
                        href: pageRoot + 'admin/status_ipv6.asp'
                    }
     ,
     {
      name: '<% multilang(LANG_PON); %>',
      href: pageRoot + 'admin/status_pon.asp'
     },
     ,
     {
      name: '<% multilang(LANG_VOIP); %>',
      href: pageRoot + 'voip_sip_status_new_web.asp'
     }
                ]
            }
        ]
    };
 sub1 = {
  key: 1,
  active: '0-0',
  items: [
            {
                collapsed: false,
                name: '<% multilang(LANG_WIZARD); %>',
                items: [
                    {
                        name: '<% multilang(LANG_SETUP_WIZARD); %>',
                        href: pageRoot + 'admin/wizard_screen_menu.asp'
                    }
                ]
            }
        ]
    };
 sub2 = {
  key: 2,
  active: '0-0',
  items: [
            {
                collapsed: false,
                name: '<% multilang(LANG_LAN); %>',
                items: [
                    {
                        name: '<% multilang(LANG_LAN_INTERFACE_SETTINGS); %>',
                        href: pageRoot + 'admin/tcpiplan.asp'
                    }
                ]
            }
        ]
    };
    sub4 = {
        key: 4,
        active: '0-0',
        items: [
            {
                collapsed: false,
                name: '<% multilang(LANG_WAN); %>',
                items: [
     {
      name: '<% multilang(LANG_PON_WAN); %>',
      href: pageRoot + '/admin/multi_wan_generic_admin.asp'
     }
                ]
         }
        ]
    };
 sub5 = {
  key: 5,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_SERVICE); %>',
    items: [
     {
      name: '<% multilang(LANG_DHCP); %>',
      href: pageRoot + 'dhcpd.asp'
     }
     ,
     {
      name: '<% multilang(LANG_DYNAMIC_DNS); %>',
      href: pageRoot + 'ddns.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IGMP_PROXY); %>',
      href: pageRoot + 'igmproxy.asp'
     }
     ,
     {
      name: '<% multilang(LANG_UPNP); %>',
      href: pageRoot + 'upnp.asp'
     }
     ,
     {
      name: '<% multilang(LANG_RIP); %>',
      href: pageRoot + 'rip.asp'
     }
     ,
     {
      name: '<% multilang(LANG_DMS); %>',
      href: pageRoot + 'dms.asp'
     }
     ,
     {
      name: '<% multilang(LANG_SAMBA); %>',
      href: pageRoot + 'samba.asp'
     }
    ]
   },
   {
    collapsed: true,
    name: '<% multilang(LANG_FIREWALL); %>',
    items: [
     {
      name: '<% multilang(LANG_ALG); %>',
      href: pageRoot + 'algonoff.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IP_PORT_FILTERING); %>',
      href: pageRoot + 'fw-ipportfilter.asp'
     }
     ,
     {
      name: '<% multilang(LANG_MAC_FILTERING); %>',
      href: pageRoot + 'fw-macfilter.asp'
     }
     ,
     {
      name: '<% multilang(LANG_PORT_FORWARDING); %>',
      href: pageRoot + 'fw-portfw.asp'
     }
     ,
     {
      name: '<% multilang(LANG_URL_BLOCKING); %>',
      href: pageRoot + 'url_blocking.asp'
     }
     ,
     {
      name: '<% multilang(LANG_DOMAIN_BLOCKING); %>',
      href: pageRoot + 'domainblk.asp'
     }
     ,
     {
      name: '<% multilang(LANG_PARENTAL_CONTROL); %>',
      href: pageRoot + 'parental-ctrl.asp'
     }
     ,
     {
      name: '<% multilang(LANG_DMZ); %>',
      href: pageRoot + 'fw-dmz.asp'
     }
    ]
   }
  ]
 };
 sub6 = {
  key: 6,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_ADVANCE); %>',
    items: [
     {
      name: '<% multilang(LANG_ARP_TABLE); %>',
      href: pageRoot + 'admin/arptable.asp'
     }
     ,
     {
      name: '<% multilang(LANG_BRIDGING); %>',
      href: pageRoot + 'admin/bridging.asp'
     }
     ,
     {
      name: '<% multilang(LANG_ROUTING); %>',
      href: pageRoot + 'admin/routing.asp'
     }
     ,
     {
      name: '<% multilang(LANG_INTERFACE_GROUPING); %>',
      href: pageRoot + 'admin/interface_grouping.asp'
     }
     ,
     {
      name: '<% multilang(LANG_OTHERS); %>',
      href: pageRoot + 'admin/others.asp'
     }
    ]
   }
   ,
   {
    collapsed: true,
    name: '<% multilang(LANG_IPV6); %>',
    items: [
     {
      name: '<% multilang(LANG_IPV6_ROUTING); %>',
      href: pageRoot + 'routing_ipv6.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IP_PORT_FILTERING); %>',
      href: pageRoot + 'fw-ipportfilter-v6_IfId.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IPV6_ACL); %>',
      href: pageRoot + 'aclv6.asp'
     }
    ]
   }
  ]
 };
 sub7 = {
  key: 7,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_DIAGNOSTICS); %>',
    items: [
     {
      name: '<% multilang(LANG_PING); %>',
      href: pageRoot + 'admin/ping.asp'
     }
     ,
     {
                        name: '<% multilang(LANG_PING); %>6',
                        href: pageRoot + 'ping6.asp'
                    }
     ,
                    {
                        name: '<% multilang(LANG_TRACERT); %>',
                        href: pageRoot + 'tracert.asp'
                    }
     ,
                    {
                        name: '<% multilang(LANG_TRACERT); %>6',
                        href: pageRoot + 'tracert6.asp'
                    }
    ]
   }
  ]
 };
    sub8 = {
        key: 8,
        active: '0-0',
        items: [
            {
                collapsed: false,
                name: '<% multilang(LANG_ADMIN); %>',
                items: [
     {
      name: '<% multilang(LANG_COMMIT_REBOOT); %>',
      href: pageRoot + 'admin/reboot.asp'
     }
     ,
     {
      name: '<% multilang(LANG_MULTI_LINGUAL_SETTINGS); %>',
      href: pageRoot + 'multi_lang.asp'
     }
     ,
     {
      name: '<% multilang(LANG_BACKUP_RESTORE); %>',
      href: pageRoot + 'admin/saveconf.asp'
     }
     ,
     {
      name: '<% multilang(LANG_SYSTEM_LOG); %>',
      href: pageRoot + 'admin/syslog.asp'
     }
     ,
     {
      name: '<% multilang(LANG_PASSWORD); %>',
      href: pageRoot + '/admin/user-password.asp'
     }
     ,
     {
      name: '<% multilang(LANG_FIRMWARE_UPGRADE); %>',
      href: pageRoot + 'admin/upgrade.asp'
     }
     ,
     {
      name: '<% multilang(LANG_ACL); %>',
      href: pageRoot + 'admin/acl.asp'
     }
     ,
     {
      name: '<% multilang(LANG_TIME_ZONE); %>',
      href: pageRoot + 'admin/tz_admin.asp'
     }
    ]
            }
        ]
    };
    sub9 = {
        key: 9,
        active: '0-0',
        items: [
            {
                collapsed: false,
                name: '<% multilang(LANG_STATISTICS); %>',
                items: [
     {
      name: '<% multilang(LANG_INTERFACE); %>',
      href: pageRoot + 'admin/stats.asp'
     }
     ,
     {
      name: '<% multilang(LANG_PON_STATISTICS); %>',
      href: pageRoot + '/admin/pon-stats.asp'
     }
    ]
      }
  ]
 };
    side.push(sub0);
 side.push(sub1);
 side.push(sub2);
    side.push(sub4);
 side.push(sub5);
 side.push(sub6);
 side.push(sub7);
 side.push(sub8);
 side.push(sub9);
    return side;
}
function adaptNav(side, key) {
    key = (key - 0)
        || 0;
        var sideObj = {};
    for (var i = 0; i < side.length; i++) {
        if (side[i] && side[i].key === key) {
            sideObj.active = side[i].active;
            sideObj.items = side[i].items;
            for (var j = 0; j < sideObj.items.length; j++) {
                sideObj.items[j].index = j;
            }
            return sideObj;
        }
    }
}
function renderSide(key) {
    var side = adaptNav(generateSide(), key);
    var tpl = $('#side-tmpl').html();
    var html = juicer(tpl, side);
    $('#side').html(html);
}
function setActive(items, current) {
    $(items).removeClass('active');
    $(current).addClass('active');
}
function setAccordion(item) {
    var $item = $(item);
    var className = 'collapsed';
    var $currentLi = $item.parents('li');
    var $allLi = $item.parents('#side').children('li');
    var $currentContent = $currentLi.children('ul');
    $allLi.addClass(className);
    $currentLi.removeClass(className);
}
