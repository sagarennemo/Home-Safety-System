import { defineStore } from 'pinia'
import { ref } from 'vue'

export const useAuthStore = defineStore(
  'auth',
  () => {
    const username = ref('')
    const pin = ref('')

    return { username, pin }
  },
  { persist: true },
)

export const useSettingsStore = defineStore(
  'settings',
  () => {
    const isArmed = ref(true)
    const sensors = ref([
      { id: 'motion', name: 'Motion detector', enabled: true },
      { id: 'flame', name: 'Flame sensor', enabled: true },
      { id: 'sound', name: 'Sound sensor', enabled: true },
      { id: 'temp and hum', name: 'Temperature and Humidity sensor', enabled: true },
    ])

    const activity = ref([])

    const addActivity = (message) => {
      activity.value.unshift({
        message,
        time: new Date().toLocaleTimeString(),
      })

      while (activity.value.length > 5) {
        activity.value.pop()
        }
      }

    const changeState = () => {
      isArmed.value = !isArmed.value

      addActivity(isArmed.value ? 'System was armed' : 'System was disarmed')
      
    }

    const triggerAlarm = (type) => {
      const messages = {
        motion: 'Motion detected',
        flame: 'Flame detected',
        sound: 'Loud noise detected',
        heat: 'High temperature detected',
        cold: 'Low temperature detected',
        dry: 'Low humidity detected',
        wet: 'High humidity detected'
        }

        addActivity(messages[type] || 'Unknown alert')
}
    return { isArmed, sensors, changeState, activity, triggerAlarm }
  },

  { persist: true },

)
