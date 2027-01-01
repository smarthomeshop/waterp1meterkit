"""One console reader for customer diagnostics and optional Improv Serial."""
import esphome.codegen as cg
import esphome.config_validation as cv
import esphome.final_validate as fv
from esphome import automation
from esphome.components import logger, uart
from esphome.const import CONF_ID
from esphome.core import CORE

DEPENDENCIES = ["logger"]
AUTO_LOAD = ["uart"]

ns = cg.esphome_ns.namespace("shs_selftest")
SelfTestConsole = ns.class_("SelfTestConsole", cg.Component, uart.UARTComponent)
CONFIG_SCHEMA = cv.Schema({
    cv.GenerateID(): cv.declare_id(SelfTestConsole),
    cv.Required("on_request"): automation.validate_automation(single=True),
}).extend(cv.COMPONENT_SCHEMA)


def validate(config):
    full = fv.full_config.get()
    log = full["logger"]
    if log["baud_rate"] != 115200 or log["hardware_uart"] not in (
        "UART0", "USB_SERIAL_JTAG", "USB_CDC", "UART0_SWAP"
    ):
        raise cv.Invalid("Self-test requires a bidirectional 115200 baud USB console")
    if log["level"] in ("NONE", "ERROR", "WARN"):
        raise cv.Invalid("The user self-test requires INFO messages")
    if "shs_test_serial" in full:
        raise cv.Invalid("Only one console reader may be configured")


FINAL_VALIDATE_SCHEMA = validate


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    logger.request_console(384)
    if "improv_serial" in CORE.config:
        serial = CORE.config["improv_serial"]
        if "uart_id" not in serial:
            improv = await cg.get_variable(serial[CONF_ID])
            cg.add_define("USE_IMPROV_SERIAL_UART")
            cg.add(improv.set_uart(var))
            cg.add(var.set_forward_improv(True))
    await automation.build_automation(var.get_request_trigger(), [], config["on_request"])
