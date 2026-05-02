import { mount } from '@vue/test-utils'
import Home from '@/pages/Home.vue'
import { createTestingPinia } from '@pinia/testing'
import { vi, test, expect} from 'vitest'

test('render Home page', () => {
    const wrapper = mount(Home) 
    
    expect(wrapper.find('.alarm-control').exists()).toBe(true)
    expect(wrapper.text()).toContain('Alarm Control')
})

